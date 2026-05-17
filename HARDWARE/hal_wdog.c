/********************************** (C) COPYRIGHT *******************************
 * File Name          : bsp_wdog.c
 * Author             : KY
 * Version            : V1.0
 * Date               : 2023/12/06
 * Description        : STC32G的看门狗相关接口
 *********************************************************************************
 * Copyright  (c) 2023 ShenZheng KY Co., Ltd.
 * Attention: None
 *******************************************************************************/
#include "hal_wdog.h"
#include "OS_system.h"
#include "stc.h"


/*****************************************************************************
函数声明：
******************************************************************************/
void WDOG_Init(void);
void WDOG_Task(void);

/*****************************************************************************
函数定义：
******************************************************************************/

/*
 * @brief   看门狗初始化
 * @param   None
 * @return  None
 * @details 休眠唤醒后需要调用复位短组合键功能
 */
void hal_WDOG_Init(void)
{        
	RSTFLAG |= 0x04;   	                                    //设置看门狗复位需要检测P3.2的状态，否则看门狗复位后进入USB下载模式
    WDT_CONTR = (D_EN_WDT + D_CLR_WDT + D_WDT_SCALE_64);    // 喂狗
}


/*
 * @brief   看门狗喂狗接口
 * @param   None
 * @return  None
 * @details None
 */
void hal_WDOG_Task(void)
{
	WDT_CONTR = (D_EN_WDT + D_CLR_WDT + D_WDT_SCALE_64);    // 喂狗
}

