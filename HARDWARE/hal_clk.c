/********************************** (C) COPYRIGHT *******************************
 * File Name          : hal_clk.c
 * Author             : KY
 * Version            : V1.0
 * Date               : 2024/04/09
 * Description        : 提供了系统时钟配置的api
 *********************************************************************************
 * Copyright  (c) 2024 ShenZheng KY Co., Ltd.
 * Attention: 
 *******************************************************************************/
#include "hal_clk.h"
#include "stc.h"


/**
 * @brief   系统时钟初始化
 * @param   None
 * @return  None
 * @details None
 */
void hal_SysClock_Init(void)
{
    WTST = 0;  		//设置程序指令延时参数，赋值为0可将CPU执行指令的速度设置为最快
    EAXFR = 1; 		//扩展寄存器(XFR)访问使能
    CKCON = 0; 		//提高访问XRAM速度

    P3M0 &= ~0x03;
    P3M1 |= 0x03;
    
    USBCLK = 0x00;
    USBCON = 0x90;
    IRC48MCR = 0x80; while (!(IRC48MCR & 0x01));

	HIRCCR = 0x80;          // 启动内部 IRC
    while (!(HIRCCR & 1));      
    IRTRIM = CHIPID11;  	///> 22.1184Hz.
    VRTRIM = CHIPID23;
    IRCBAND = 0x82;
    CLKDIV = 0;
    CLKSEL = 0x00;          // 选择内部 IRC ( 默认 )
}
