#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "usart2.h"
#include "stdio.h"
#include "esp8266.h"
#include "timer.h"
#include "OLED.h"
/*继电器(11.23)*/
#include "relay.h"
/*ina22a(4.1)*/
#include "ina226.h"
#include "inaiic.h"
/*供电*/
#include "power.h"
/*函数声明*/
void GPIO_Configuration(void);
void transmitData();

int i=0,j=0;
/*状态机变量:用来分离不同时间传输数据*/
typedef enum {
    STATE_TEMPERATURE,
    STATE_HUMIDITY,
    STATE_LUMINANCE,
    STATE_CO2,
	  STATE_SOIL_TEMPERATURE, // 土壤温度
    STATE_SOIL_HUMIDITY,    // 土壤湿度
    STATE_COUNT // 用于计算状态总数
} DataState;

DataState currentState = STATE_TEMPERATURE;

char dispBuff[100];
char a[] = "Temperature01_01";

			int voltage=0;//单位是mv
			int current=0;//单位是ma
			int power=0;//单位是mw,除以1000为w

int main(void)
{		

	// 初始化GPIO
		GPIO_Config();
		Set_GPIO_High(); // 设置高电平（3.3V）

		delay_init();	    	 //延时函数初始化	  
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //设置NVIC中断分组2:2位抢占优先级，2位响应优先级
		TIM3_Int_Init(10-1,7200-1);//10Khz的计数频率，计数到10为1ms
		uart_init(115200);	 //串口初始化为115200
		usart2_init(115200);	 //串口2初始化为115200
		OLED_Init(); 	
		OLED_Clear();
		OLED_ShowString(4, 1, "Wait...");
		ESP8266_Init();			//ESP8266初始化
		OLED_ShowString(4, 1, "Start   ");
		GPIO_Configuration();
		
		/*继电器初始化*/
		PA1_Init();
		/*ina226初始化(4.1)*/
		IIC_Init();
			printf("INA226 Test!!!\r\n");	
		do
		{	
			printf("INA226 Initing!!!\r\n");
			delay_ms(200);
		}while(INA226_Read2Byte(ID_Reg)!=0x2260);
		INA226_Init();
		printf("INA226 Init OK!!!\r\n");
		
		




	while(1)
	{
		
		/*通过中断中对relayswitch的处理判断是否启动继电器*/
		switch(relayswitch){
			case 1:{
					GPIO_SetBits(GPIOA, GPIO_Pin_1); // 继电器工作
					break;
					};
			case 0:{
					GPIO_ResetBits(GPIOA, GPIO_Pin_1);//继电器停止工作
					break;
					};						
		}
		
//		 //功率测量
//		if (Time_1s_2 >= 1) {
//					
//        Time_1s_2 = 0; // 重置计时器
////				printf("Show data**************\r\n");
////				printf("data=%-5d, Bus_V  =%f mV\r\n", INA226_Read2Byte(Bus_V_Reg),INA226_Read2Byte(Bus_V_Reg)*1.25);
////				printf("data=%-5d, Shunt_V=%f mV\r\n", INA226_Read2Byte(Shunt_V_Reg),INA226_Read2Byte(Shunt_V_Reg)*2.5*0.001);
////				printf("data=%-5d, Curent =%f mA\r\n", INA226_Read2Byte(Current_Reg),INA226_Read2Byte(Current_Reg)*0.02);
////				printf("data=%-5d, Power  =%f mW\r\n", INA226_Read2Byte(Power_Reg),INA226_Read2Byte(Power_Reg)*0.02*25);

//			
//			  int voltage=INA226_Read2Byte(Bus_V_Reg)*1.25;//单位是mv
//			  int current=INA226_Read2Byte(Current_Reg)*0.02;//单位是ma
//			  int power=(INA226_Read2Byte(Power_Reg)*0.02*25);//单位是mw,除以1000为w
//			  /*
//					电压单位使用mv(因为云端传输只能传int),
//					电流单位使用ma,
//					功率单位使用mw
//					在后端阿里云接收部分修改为v
//				*/
//				ESP8266_Send(VOLTAGE_KEY, voltage);	
//				delay_ms(300);
//				//ESP8266_Send(POWER_KEY, power);	
////			  ESP8266_Send(POWER_KEY, power);	
////				delay_ms(300);			
////			  ESP8266_Send(CURRENT_KEY, current);	
//				}
        transmitData();
		
	}
}
//=============================================================================
//文件名称：GPIO_Configuration
//功能概要：GPIO初始化
//参数说明：无
//函数返回：无
//=============================================================================
void GPIO_Configuration(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  
  RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOC , ENABLE); 						 
//=============================================================================
//LED -> PC13
//=============================================================================			 
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
  GPIO_Init(GPIOC, &GPIO_InitStructure);
}

/*
  函数名称:状态机数据处理
  功能:每秒传输一种数据到云端
*/
void transmitData() {
    if (Time_1s >= 1) {
        Time_1s = 0; // 重置计时器

        switch (currentState) {
					  case STATE_TEMPERATURE:
						{
            voltage=INA226_Read2Byte(Bus_V_Reg)*1.25;//单位是mv
							ESP8266_Send(VOLTAGE_KEY, voltage);	
						}
						    break;
            case STATE_HUMIDITY:
           current=INA226_Read2Byte(Current_Reg)*0.02;//单位是ma
					ESP8266_Send(CURRENT_KEY, current);		
                break;
            case STATE_LUMINANCE:
           power=(INA226_Read2Byte(Power_Reg)*0.02*25);//单位是mw,除以1000为w
						 ESP8266_Send(POWER_KEY, power);	
                break;
            case STATE_CO2:

                break;
						case STATE_SOIL_TEMPERATURE:
						
                break;
						case STATE_SOIL_HUMIDITY:
                // 土壤湿度处理逻辑
                break;
        }

        // 切换到下一个状态
        currentState = (DataState)((currentState + 1) % STATE_COUNT);
    }
}

