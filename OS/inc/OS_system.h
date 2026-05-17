#ifndef __OS_SYSTEM_H__
#define __OS_SYSTEM_H__

#include "stc.h"
#include <stdio.h>
#include <string.h>

/*****************************************************************************
队列函数声明：
******************************************************************************/

void S_QueueEmpty(unsigned char** head, unsigned char** tail, unsigned char* qbuf);
void S_QueueDataIn(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen);
unsigned short S_QueueDataOut(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen);
unsigned short S_QueueDataITOut(unsigned char** head, unsigned char** tail, unsigned char* qbuf, unsigned short qlen, unsigned char* xbuf, unsigned short xlen);
unsigned short S_QueueDataLen(unsigned char** head, unsigned char** tail, unsigned short qlen);


/*****************************************************************************
队列宏定义接口：
******************************************************************************/

#define QueueEmpty(x)           S_QueueEmpty((unsigned char**)(&(x).head), (unsigned char**)(&(x).tail), (unsigned char*)((x).buff))
#define QueueDataIn(x,y,z)      S_QueueDataIn((unsigned char**)(&(x).head), (unsigned char**)(&(x).tail), (unsigned char*)((x).buff), sizeof(x.buff), y, z)
#define QueueDataOut(x,y,z)     S_QueueDataOut((unsigned char**)(&(x).head), (unsigned char**)(&(x).tail), (unsigned char*)((x).buff), sizeof(x.buff), y, z)
#define QueueDataLen(x)         S_QueueDataLen((unsigned char**)(&(x).head), (unsigned char**)(&(x).tail), sizeof(x.buff))
#define QueueDataITOut(x,y,z)   S_QueueDataITOut((unsigned char**)(&(x).head), (unsigned char**)(&(x).tail), (unsigned char*)((x).buff), sizeof(x.buff), y, z)


/*****************************************************************************
数据类型定义：
******************************************************************************/

typedef struct {unsigned char* head; unsigned char* tail; unsigned char buff[4+1];  }Queue4;
typedef struct {unsigned char* head; unsigned char* tail; unsigned char buff[32+1]; }Queue32;
typedef struct {unsigned char* head; unsigned char* tail; unsigned char buff[128+1];}Queue128;
typedef struct {unsigned char* head; unsigned char* tail; unsigned char buff[256+1];}Queue256;
typedef struct {unsigned char* head; unsigned char* tail; unsigned char buff[512+1];}Queue512;


//CPU临界段枚举
typedef enum
{
	CPU_ENTER_CRITICAL,			
	CPU_EXIT_CRITCAL			
}CPU_EA_TYPEDEF;


//声明一个函数指针类型，指向系统临界段控制函数
typedef void (*CPU_Interrupt_CallBack_t)(CPU_EA_TYPEDEF Cmd,unsigned char *State);


//任务id枚举
typedef enum
{
	OS_TASK1 = 0,	
	OS_TASK2,
	OS_TASK3,
	OS_TASK4,
	OS_TASK_SUM,		
}OS_TaskIDTypeDef;


//系统任务运行状态枚举
typedef enum
{
	OS_SLEEP,			//任务休眠
	OS_PUTUP,			//任务挂起
	OS_RUN,				//任务运行
}OS_TaskStatusTypeDef;


//任务类型对应
typedef struct
{
	void(*task)(void);					//指向任务接口
	OS_TaskStatusTypeDef  RunFlag;		//任务运行状态
	unsigned short RunPeriod;			//周期运行的时间片	
	unsigned short RunTime;				//任务初始时间片
}OS_TaskTypeDef;


//指向系统临界段控制函数声明
extern CPU_Interrupt_CallBack_t CPU_InterruptCrl;

//系统时间戳
extern volatile uint32_t OS_Tickcnt;  


/*****************************************************************************
宏定义区：
******************************************************************************/

//调度器调度频率（单位：Hz）
#define OSFREQUE			1000UL


//使用临界段需要的宏定义
#define  CPU_SR_ALLOC()						unsigned char Inq = 0

//进入临界段的宏定义
#define  OS_CRITICAL_ENTER()				do{ if(CPU_InterruptCrl != NULL)			   \
												CPU_InterruptCrl(CPU_ENTER_CRITICAL,&Inq); \
											}while(0)
																			 
																			 
//退出临界段的宏定义
#define  OS_CRITICAL_EXIT()					do{ if(CPU_InterruptCrl != NULL)			   \
												CPU_InterruptCrl(CPU_EXIT_CRITCAL,&Inq);	\
											}while(0)


/*
 * @brief  调度器中断开关
 * @param  n：            开关选项
 * @arg    0：关闭调度器中断	 1:开启调度器中断
 * @details None
 */											
//#define  OS_RUNSWITCH(n)                    do{ ET0 = n; }while(0)
																									

																			
/*****************************************************************************
函数声明：
******************************************************************************/

void CPU_InterrruptCBSRegister(CPU_Interrupt_CallBack_t pInt);
void OS_TaskInit(void);

unsigned char OS_CreatTask(	unsigned char 			TaskID,
							void       		 (*Task)(void),
							unsigned short	 	    IniTim,
							unsigned short	  	    Period,
							OS_TaskStatusTypeDef    State);

unsigned char OS_DeleteTask(unsigned char TaskID);
unsigned char OS_PutUpTask(unsigned char TaskID);													 
unsigned char OS_RecoverTask(unsigned char TaskID, OS_TaskStatusTypeDef State);
void OS_ClockInterruptHandle(void);	
unsigned char OS_SetTaskDisTim(unsigned char TaskID, unsigned short IniTim, unsigned short	Period, OS_TaskStatusTypeDef State);											 
void OS_Start(void);
unsigned short OSMsTick(uint32_t ms);	
							
																			
#endif



