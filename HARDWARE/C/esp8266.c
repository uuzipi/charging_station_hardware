#include "esp8266.h"
#include "usart2.h"
#include "string.h"
#include "delay.h"

unsigned char Property_Data[2];		//数据保存数组
/**
 * @brief 初始化ESP8266模块
 * @note 配置WiFi模式，连接WiFi，并建立MQTT连接
 */
void ESP8266_Init(void)
{
    /* 配置WiFi工作模式为Station模式 */
    esp8266_send_cmd(WIFI_MODE_CMD, "OK", 50);
    
    /* 让WiFi模块重启 */
    esp8266_send_cmd(WIFI_RESET_CMD, "ready", 50);
    delay_ms(1000);  /* 等待模块重启完成 */
    
    /* 连接WiFi网络 - 使用宏定义自动构建命令，不再需要手动修改 */
    esp8266_send_cmd(WIFI_CONN_CMD, "WIFI GOT IP", 300);
    
    /* 配置MQTT用户属性 */
    esp8266_send_cmd(MQTT_SET_CMD, "OK", 100);
    
    /* 配置MQTT客户端ID */
    esp8266_send_cmd(MQTT_CLIENT_CMD, "OK", 100);
    
    /* 连接MQTT服务器 */
    esp8266_send_cmd(MQTT_CONN_CMD, "OK", 300);
}

//void ESP8266_Init(void)
//{
//	esp8266_send_cmd("AT+CWMODE=1","OK",50);	//配置WiFi工作模式为Station模式:就是ESP8266模块去连接自己家的wifi,
//															//手机也连接自己家的wifi然后实现了手机和WiFi模块的通信,(自己家wifi相当于一个中介)
//	//让Wifi模块重启的命令
//	esp8266_send_cmd("AT+RST","ready",50);
//	delay_ms(1000);
//	//让模块连接上自己的路由
//	esp8266_send_cmd("AT+CWJAP=\"BBCDE\",\"12345678\"","WIFI GOT IP",300);
//	//AT+MQTTUSERCFG - 配置 MQTT 用户属性
//	esp8266_send_cmd(MQTT_set,"OK",100);
//	//配置 MQTT 客户端 ID
//	esp8266_send_cmd(MQTT_Client,"OK",100);
//	//连接指定 MQTT协议
//	esp8266_send_cmd(MQTT_Pass,"OK",300);
//}

//向ESP8266发送命令
//cmd:发送的命令字符串;ack:期待的应答结果,如果为空,则表示不需要等待应答;waittime:等待时间(单位:10ms)
//返回值:0,发送成功(得到了期待的应答结果);1,发送失败
u8 esp8266_send_cmd(char *cmd,char *ack,u16 waittime)
{
	u8 res=0; 
	USART2_RX_STA=0;
	u2_printf("%s\r\n",cmd);
	if(ack&&waittime)		
	{
		while(--waittime)	
		{
			delay_ms(10);
			if(USART2_RX_STA&0X8000)
			{
				if(esp8266_check_cmd(ack))
				{
					printf("ack:%s\r\n",(u8*)ack);//后面最好改为oled显示这个应答
					break;
				}
					USART2_RX_STA=0;
			}
		}
		if(waittime==0)res=1; 
	}
	return res;
} 
//ESP8266发送命令后,检测接收到的应答
//str:期待的应答结果
//返回值:0,没有得到期待的应答结果;其他,期待应答结果的位置(str的位置)

u8* esp8266_check_cmd(char *str)
{
	char *strx=0;
	if(USART2_RX_STA&0X8000)		//接收到一次数据了
	{ 
		USART2_RX_BUF[USART2_RX_STA&0X7FFF]=0;//添加结束符
		strx=strstr((const char*)USART2_RX_BUF,(const char*)str);
	} 
	return (u8*)strx;
}

/*****************************************************
*函数名称：ESP8266_Send(char *property,int Data)
*函数功能：向云端发送数据
*入口参数：char *property,int Data （属性）（数据）
*出口参数：void
*****************************************************/
void ESP8266_Send(char *property,int Data)
{
	USART2_RX_STA=0;
	u2_printf("AT+MQTTPUB=0,\"%s\",\"{\\\"%s\\\":%d}\",1,0\r\n",post,property,Data);
}
/*3.20*/
//void ESP8266_Send(char *property, int Data)
//{
//    char mqtt_buffer[128];  // 确保缓冲区足够大
//    USART2_RX_STA = 0;  // 清除接收标志位
//    
//    // 格式化MQTT发布命令
//    sprintf(mqtt_buffer, "AT+MQTTPUB=0,\"%s\",\"{\\\"%s\\\":%d}\",1,0", post, property, Data);
//    
//    // 使用esp8266_send_cmd发送命令，等待OK响应，超时时间100ms
//    esp8266_send_cmd(mqtt_buffer, "OK", 100);
//}

