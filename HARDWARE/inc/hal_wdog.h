#ifndef __BSP_WDOG_H__
#define __BSP_WDOG_H__


/*****************************************************************************
宏定义区：
******************************************************************************/

/* 看门狗运行参数 */
#define D_WDT_FLAG          (1<<7)   //看门狗溢出位（溢出时硬件置1）
#define D_EN_WDT            (1<<5)   //看门狗使能位
#define D_CLR_WDT           (1<<4)   //看门狗定时器清零位
#define D_IDLE_WDT          (1<<3)   //看门狗控制位（1： 启动看门狗计数， 0：停止看门狗计数）


/* 看门狗分频系数 */
#define D_WDT_SCALE_2       0       
#define D_WDT_SCALE_4       1
#define D_WDT_SCALE_8       2      
#define D_WDT_SCALE_16      3
#define D_WDT_SCALE_32      4
#define D_WDT_SCALE_64      5
#define D_WDT_SCALE_128     6
#define D_WDT_SCALE_256     7

//喂狗
#define WDOG_COUNTER()      do { WDT_CONTR = (D_EN_WDT + D_CLR_WDT + D_WDT_SCALE_64); }while(0)



/*****************************************************************************
函数声明：
******************************************************************************/

void hal_WDOG_Init(void);

#endif /* __BSP_WDOG_H__ */

