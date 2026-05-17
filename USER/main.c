/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : KY
 * Version            : V1.0
 * Date               : 2024/4/26
 * Description        : main.c文件，完成硬件驱动层和逻辑层初始化，创建相关任务并
 *                     启动任务调度。
 *********************************************************************************
 * Copyright  (c) 2024  Co., Ltd.
 * Attention: 
 *******************************************************************************/
#include "CPU.h"
#include "OS_system.h"

	
void main(void)
{
	hal_SysClock_Init();
	OS_TaskInit();
	
//	OS_CreatTask(OS_TASK1, NULL, 0, 1, OS_RUN);
//	OS_CreatTask(OS_TASK1, mid_task_thread_entry, 0, 1, OS_RUN);
//	OS_CreatTask(OS_TASK2, hal_task_thread_entry, 0, 1, OS_RUN);
//	OS_CreatTask(OS_TASK3, app_task_thread_entry, 0, 10, OS_RUN);
	
	CPU_Init();
	OS_Start();	
}

