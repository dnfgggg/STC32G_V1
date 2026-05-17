/*---------------------------------------------------------------------*/
/* --- STC MCU Limited ------------------------------------------------*/
/* --- STC 1T Series MCU Demo Programme -------------------------------*/
/* --- Mobile: (86)13922805190 ----------------------------------------*/
/* --- Fax: 86-0513-55012956,55012947,55012969 ------------------------*/
/* --- Tel: 86-0513-55012928,55012929,55012966 ------------------------*/
/* --- Web: www.STCMCU.com --------------------------------------------*/
/* --- Web: www.STCMCUDATA.com  ---------------------------------------*/
/* --- QQ:  800003751 -------------------------------------------------*/
/* 如果要在程序中使用此代码,请在程序中注明使用了STC的资料及程序        */
/*---------------------------------------------------------------------*/

#include "stc.h"
#include "timer.h"


void Delay5us(void)	//@22.1184MHz
{
	unsigned long edata i;

	_nop_();
	_nop_();
	i = 26UL;
	while (i) i--;
}


void Delay20us()		//@24.000MHz
{
	unsigned long i;

	_nop_();
	_nop_();
	_nop_();
	i = 118UL;
	while (i) i--;
}


void Delay15ms()		//@22.1184MHz
{
	unsigned long i;

	_nop_();
	_nop_();
	i = 82942UL;
	while (i) i--;
}

void Delay1us()		//@22.1184MHz
{
	unsigned long i;

	_nop_();
	i = 4UL;
	while (i) i--;
}


void Delay200us()		//@22.1184MHz
{
	unsigned long i;

	_nop_();
	_nop_();
	_nop_();
	i = 1104UL;
	while (i) i--;
}


void Delay1ms()		//@22.1184MHz
{
	unsigned long i;

	_nop_();
	i = 5528UL;
	while (i) i--;
}

void Delay30us(void)	//@22.1184MHz
{
	unsigned long edata i;

	_nop_();
	_nop_();
	_nop_();
	i = 164UL;
	while (i) i--;
}

void Delay40us(void)	//@22.1184MHz
{
	unsigned long edata i;

	i = 220UL;
	while (i) i--;
}


void Delay50us(void)	//@22.1184MHz
{
	unsigned long edata i;

	_nop_();
	i = 275UL;
	while (i) i--;
}




