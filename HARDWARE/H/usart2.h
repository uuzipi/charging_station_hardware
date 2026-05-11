#ifndef __USART2_H
#define __USART2_H 
#include "sys.h"
#include "stdio.h"	  

#define USART2_MAX_RECV_LEN		600					//最大接收缓存字节数
#define USART2_MAX_SEND_LEN		600					//最大发送缓存字节数
#define USART2_RX_EN 			1					//0,不接收;1,接收.

/*宏定义前缀和编号(接收部分)*/
#define REHOUR_PREFIX "\"selectedHour"
#define RETEMP_PREFIX "\"Temperature"

#define COMMON_SUFFIX "01_01"        // 通用的后缀

// 组合接收键名（添加冒号以匹配 JSON 格式）
#define RETEMP_KEY RETEMP_PREFIX COMMON_SUFFIX "\":"  // "Temperature01_01":
#define REHOUR_KEY REHOUR_PREFIX COMMON_SUFFIX "\":"  // "selectedHour01_01":


/*宏定义前缀和编号(发送部分)*/
#define TEMP_PREFIX "Temperature"    // 温度前缀
#define HUM_PREFIX "Humidity"        // 湿度前缀
#define LUM_PREFIX "Luminance"       // 光照前缀
#define CO2_PREFIX "Carbon"          // CO2 前缀
#define SOIL_HUM_PREFIX "Soil_Hum"   // 土壤湿度前缀
#define POWER_PREFIX "power"         // 功率前缀（小写）
#define VOLTAGE_PREFIX "voltage"     // 电压前缀（小写）
#define CURRENT_PREFIX "current"     // 电流前缀（小写）
#define STATUS_PREFIX "status"       // 状态前缀（小写）

// 组合发送键名
#define TEMP_KEY TEMP_PREFIX COMMON_SUFFIX	// Temperature01_01
#define HUM_KEY HUM_PREFIX COMMON_SUFFIX	// Humidity01_01
#define LUM_KEY LUM_PREFIX COMMON_SUFFIX	// Luminance01_01
#define CO2_KEY CO2_PREFIX COMMON_SUFFIX	// Carbon01_01
#define SOIL_HUM_KEY SOIL_HUM_PREFIX COMMON_SUFFIX
#define POWER_KEY POWER_PREFIX COMMON_SUFFIX    // power01_01
#define VOLTAGE_KEY VOLTAGE_PREFIX COMMON_SUFFIX // voltage01_01
#define CURRENT_KEY CURRENT_PREFIX COMMON_SUFFIX // current01_01
#define STATUS_KEY STATUS_PREFIX COMMON_SUFFIX   // status01_01


/*全局变量声明*/
extern u8  USART2_RX_BUF[USART2_MAX_RECV_LEN]; 		//接收缓冲,最大USART3_MAX_RECV_LEN字节
extern u16 USART2_RX_STA;   						//接收数据状态

void usart2_init(u32 bound); 
void u2_printf(char* fmt,...);


/*全局变量声明*/
extern int relaystaRe;
extern int hourValue; // 初始化为无效值



#endif	   
















