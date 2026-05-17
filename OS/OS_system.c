/*******************************************************************************
 * @file    OS_system.c
 * @author  YingDaLuo
 * @version V1.0.0
 * @date    2021-10-22
 * @brief   System source file.
 ******************************************************************************/
#include <stdio.h>
#include "OS_system.h"	
																	

//任务控制块组
OS_TaskTypeDef volatile xdata OS_TCB[OS_TASK_SUM];


//临界段控制函数指针
CPU_Interrupt_CallBack_t CPU_InterruptCrl = (CPU_Interrupt_CallBack_t)NULL;

volatile uint32_t OS_Tickcnt = 0x00000000;


/**
 * @brief   注册CPU临界段的控制函数
 * @param   pInt： 	临界段控制函数地址
 * @return  None
 * @details 使用临界段时需要调用该函数，否则临界段无法使用
 */
void CPU_InterrruptCBSRegister(CPU_Interrupt_CallBack_t pInt)
{
	if (CPU_InterruptCrl == NULL)
	{
		CPU_InterruptCrl = pInt;
	}
}


/**
 * @brief   毫秒转换为系统调度节拍
 * @param   ms：   毫秒数
 * @return  返回对应的时钟节拍
 * 
 * @details 若时钟节拍与毫秒数不匹配，则向上加一个时钟节拍。
 * 		   （例如时钟节拍为10ms，参数ms为19ms，则返回值为2，表示两个时钟节拍 = 20ms）。
 */
unsigned short OSMsTick(uint32_t ms)
{
	unsigned long tick; 

	tick =  OSFREQUE * (ms / 1000);
	tick += (OSFREQUE * (ms % 1000) + 999) / 1000;

	return ((unsigned short)(tick & 0x0000FFFF));
}


/**
 * @brief   任务控制块初始化
 * @param   None
 * @return  None
 * @details 该函数在调度器未启动且无任务创建的情况下使用。
 */
void OS_TaskInit(void)
{
	unsigned char i;
	CPU_SR_ALLOC();
	
	OS_CRITICAL_ENTER();
			
	for(i = 0; i < OS_TASK_SUM; i++)	
	{
		OS_TCB[i].task = NULL;											
		OS_TCB[i].RunFlag = OS_SLEEP;			
		OS_TCB[i].RunPeriod = 0;
		OS_TCB[i].RunTime = 0;
	}
	OS_CRITICAL_EXIT();						
}


/**
 * @brief   创建任务
 *
 * @param   TaskID：   任务ID
 * @param   Task：     任务入口
 * @param   Initim：   任务初始时钟节拍（单位：1/调度器的调度频率）
 * @param   TaskID：   任务周期执行的时钟节拍（单位：1/调度器的调度频率）
 * @param   State：    任务状态
 * 
 * @return  0：创建成功     1：无效的任务对象（或者任务ID已被注册）
 * @details None
 */
unsigned char OS_CreatTask(	unsigned char 			TaskID,
							void       		 (*Task)(void),
							unsigned short	 	    IniTim,
							unsigned short	  	    Period,
							OS_TaskStatusTypeDef    State)
{
	unsigned char err = 1;
	CPU_SR_ALLOC();
	if(TaskID >= OS_TASK_SUM) {return err;}		
	if((Period == 0)&&(State == OS_SLEEP)){return err;}
	OS_CRITICAL_ENTER();
	if(OS_TCB[TaskID].task == NULL)
	{
		OS_TCB[TaskID].task = Task;
		OS_TCB[TaskID].RunPeriod = Period;
		OS_TCB[TaskID].RunTime = IniTim;
		OS_TCB[TaskID].RunFlag = State;
		err = 0;
	}
	OS_CRITICAL_EXIT();
	return err;
}


/**
 * @brief   删除任务
 * @param   TaskID：   任务ID
 * @return  0：删除成功     1：无效的任务对象（或者任务ID未注册）
 * @details None
 */
unsigned char OS_DeleteTask(unsigned char TaskID)
{
	unsigned char err = 1;
	CPU_SR_ALLOC();
	if(TaskID >= OS_TASK_SUM) {return err;}
	
	OS_CRITICAL_ENTER();
	if(OS_TCB[TaskID].task != NULL)
	{
		OS_TCB[TaskID].task = NULL;
		OS_TCB[TaskID].RunFlag = OS_SLEEP;
		OS_TCB[TaskID].RunPeriod = 0;
		OS_TCB[TaskID].RunTime = 0;
		err = 0;
	}
	OS_CRITICAL_EXIT();
	return err;
}


/**
 * @brief   任务挂起
 * @param   TaskID：   任务ID
 * @return  0：挂起成功     1：挂起失败
 * @details None
 */
unsigned char OS_PutUpTask(unsigned char	TaskID)
{
	unsigned char err = 1;
	CPU_SR_ALLOC();
	if(TaskID >= OS_TASK_SUM) {return err;}
	
	OS_CRITICAL_ENTER();
	if(OS_TCB[TaskID].task != NULL)
	{
		err = 0;
		OS_TCB[TaskID].RunFlag = OS_PUTUP;
	}
	OS_CRITICAL_EXIT();
	return err;
}


/**
 * @brief   恢复任务运行
 *
 * @param   TaskID：   任务ID
 * @param   State：    要恢复的状态（OS_RUN or OS_SLEEP）
 * 
 * @return  0：恢复任务成功     1：恢复任务失败
 * @details 只能恢复处于挂起状态中的任务。
 */
unsigned char OS_RecoverTask(unsigned char TaskID, OS_TaskStatusTypeDef State)
{
	unsigned char err = 1;
	CPU_SR_ALLOC();
	if(TaskID >= OS_TASK_SUM || State == OS_PUTUP) {return err;}
	
	OS_CRITICAL_ENTER();
	if(OS_TCB[TaskID].task != NULL)
	{
		err = 0;
		OS_TCB[TaskID].RunFlag = State;
	}
	OS_CRITICAL_EXIT();
	return err;
}


/**
 * @brief   改变任务的调度逻辑
 *
 * @param   TaskID：   任务ID
 * @param   Initim：   任务初始时钟节拍（单位：1/调度器的调度频率）
 * @param   TaskID：   任务周期执行的时钟节拍（单位：1/调度器的调度频率）
 * @param   State：    任务状态
 * 
 * @return  0：改变调度逻辑成功     1：改变调度逻辑失败
 * @details None
 */
unsigned char OS_SetTaskDisTim(unsigned char TaskID,  unsigned short IniTim,  unsigned short Period, OS_TaskStatusTypeDef State)
{
	unsigned char err = 1;
	CPU_SR_ALLOC();
	
	if((State == OS_SLEEP)&&(Period == 0)){return err;}
	OS_CRITICAL_ENTER();
	if(OS_TCB[TaskID].task != NULL)
	{
		OS_TCB[TaskID].RunTime = IniTim;				
		OS_TCB[TaskID].RunPeriod = Period;
		OS_TCB[TaskID].RunFlag = State;
		err = 0;
	}
	OS_CRITICAL_EXIT();
	return err;
}


/**
 * @brief   任务调度函数
 * @param   None
 * @return  None
 * @details 该函数必须在系统周期定时的中断函数中调用，实现任务调度。
 */
void OS_ClockInterruptHandle(void)
{
	unsigned char i;
	
	OS_Tickcnt ++;
	for(i = 0; i < OS_TASK_SUM; i++)
	{
		if(OS_TCB[i].task != NULL)
		{
			if(OS_TCB[i].RunFlag == OS_PUTUP){continue;}
			OS_TCB[i].RunTime ++;
			if(OS_TCB[i].RunTime >= OS_TCB[i].RunPeriod)
			{
				OS_TCB[i].RunTime = 0;
				OS_TCB[i].RunFlag = OS_RUN;
			}
		}
	}
}
														

/**
 * @brief   启动OS
 * @param   None
 * @return  None
 * @details 在硬件以及OS都初始化完成后调用，该函数永远不会返回
 */
void OS_Start(void)
{
	unsigned char i;
	while(1)
	{
		for(i = 0; i < OS_TASK_SUM; i++)
		{
			if(OS_TCB[i].RunFlag == OS_RUN)
			{
				if(OS_TCB[i].RunPeriod != 0)
				{OS_TCB[i].RunFlag = OS_SLEEP;}			
				(*(OS_TCB[i].task))();
			}
		}
	}
}


/**
 * @brief   清空队列
 * @param   队头指针地址
 * @param   队尾指针地址
 * @param   队列缓存区基地址
 * @return  None
 * @details None
 */
void S_QueueEmpty(unsigned char** head, unsigned char** tail, unsigned char* qbuf)
{
    *head = qbuf;
    *tail = qbuf;
}


/**
 * @brief   队列入队
 * @param   head-队头指针地址   tail-队尾指针地址  qbuf-队列的缓存区  qlen-队列缓存区长度
 * @param   xbuf-需要入队的数据
 * @param   xlen-需要入队的数据长度
 * @return  None
 * @details None
 */
void S_QueueDataIn(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen)
{
    unsigned short i;
    	
    for (i = 0; i < xlen; i++, xbuf++)
    {
        **tail = *(xbuf);
        if (++(*tail) >= (qbuf + qlen)) { *tail = qbuf; }
        if (*tail == *head)
        {
            if (++(*head) >= (qbuf + qlen)) { *head = qbuf; }
        }
    }
}


/**
 * @brief   队列出队
 * @param   head-队头指针地址   tail-队尾指针地址  qbuf-队列的缓存区  qlen-队列缓存区长度
 * @param   xbuf-出列数据的缓存
 * @param   xlen-需要出队的数据长度
 * @return  实际出队的有效数据长度
 * @details None
 */
unsigned short S_QueueDataOut(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen)
{
    unsigned short i;
    
    for (i = 0; i < xlen; i++, xbuf++)
    {
        if (*head == *tail) { break; }
        *xbuf = **head;
        if (++(*head) >= (qbuf + qlen)) { *head = qbuf; }
    }

    return i;
}


/**
 * @brief   队列出队(中断安全)
 * @param   head-队头指针地址   tail-队尾指针地址  qbuf-队列的缓存区  qlen-队列缓存区长度
 * @param   xbuf-出列数据的缓存
 * @param   xlen-需要出队的数据长度
 * @return  实际出队的有效数据长度
 * @details None
 */
unsigned short S_QueueDataITOut(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen)
{
    unsigned short i;
	CPU_SR_ALLOC();
    
    for (i = 0; i < xlen; i++, xbuf++)
    {
		OS_CRITICAL_ENTER();
        if (*head == *tail) { OS_CRITICAL_EXIT(); break; }
        *xbuf = **head;
        if (++(*head) >= (qbuf + qlen)) { *head = qbuf; }
		OS_CRITICAL_EXIT();
    }
    return i;
}


/**
 * @brief   获取队列的长度
 * @param   head-队头指针地址   tail-队尾指针地址  qlen-队列的缓存区长度
 * @param   队尾指针地址
 * @param   队列缓存区长度
 * @return  返回队列有效数据长度
 * @details None
 */
unsigned short S_QueueDataLen(unsigned char** head, unsigned char** tail, unsigned short qlen)
{
    if (*tail > *head) { return *tail - *head; }
    if (*tail < *head) { return (*tail + qlen - *head); }
    return 0;
}







