#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//定时器 驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/3
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////   
extern unsigned int Time_1ms;
extern unsigned int Time_1s;
extern unsigned int Time_1s_2;

void TIM3_Int_Init(u16 arr,u16 psc);

/*计时变量声明*/
extern int relaycntsta;
extern int relaycnt;//继电器的计时(充电时长)
extern int relayswitch;//主函数控制继电器是否开启
#endif
