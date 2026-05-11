#ifndef	__ESP8266_H
#define	__ESP8266_H
#include "sys.h"
/*MQTT 连接参数*/
//#define clientId "a1Zw81YmcId.ESP8266|securemode=2\\,signmethod=hmacsha256\\,timestamp=1694524012615|"
//#define username "ESP8266&a1Zw81YmcId"
//#define passwd "a8bed5d35c6c689437c6ef2fa8d360044879460f6e6647fb4b8f985180ad42ca"
//#define mqttHostUrl "a1Zw81YmcId.iot-as-mqtt.cn-shanghai.aliyuncs.com"
//#define port "1883"


#define post "/k214fOqXdly/esp8266_2/user/esp8266_2"//云产品流转-ESP8266端-规则查询语句
/*post_name没有实际效果,要改传到小程序的数据还是改主程序里的a,a作为参数传入发送函数*/
#define post_name "Temperature2"

/*物模型*/
/*暂时没用,因为无法获取当前时间,无法上传物模型,通过小程序中转*/
#define postp "/sys/k214fOqXdly/esp8266_2/thing/event/property/post"  // 阿里云物模型上报主题

//#define MQTT_set	"AT+MQTTUSERCFG=0,1,\"NULL\",\"esp8266_2&k214fOqXdly\",\"cc887415cd3127026a56b65942485158cf2dc179e618b9ae1b377807b7bcb2f6\",0,0,\"\""
//#define MQTT_Client "AT+MQTTCLIENTID=0,\"k214fOqXdly.esp8266_2|securemode=2\\,signmethod=hmacsha256\\,timestamp=1736520938792|\""
//#define MQTT_Pass "AT+MQTTCONN=0,\"iot-06z00bs657evf0f.mqtt.iothub.aliyuncs.com\",1883,1"

/* MQTT 连接参数定义 */
#define MQTT_CLIENT_ID        "k214fOqXdly.esp8266_2|securemode=2,signmethod=hmacsha256,timestamp=1743506486450|"
#define MQTT_USERNAME         "esp8266_2&k214fOqXdly"
#define MQTT_PASSWORD         "2ca76ce55cf10c988d429ac415138cb8f6a1c9ecdfdc432f7c7b206a7aa6071d"
#define MQTT_HOST             "iot-06z00bs657evf0f.mqtt.iothub.aliyuncs.com"
#define MQTT_PORT             "1883"

/* WiFi 连接参数定义 */
#define WIFI_NAME             "BBCDE"
#define WIFI_PASSWORD         "12345678"

/* MQTT AT命令 */
#define MQTT_SET_CMD          "AT+MQTTUSERCFG=0,1,\"NULL\",\"" MQTT_USERNAME "\",\"" MQTT_PASSWORD "\",0,0,\"\""
#define MQTT_CLIENT_CMD       "AT+MQTTCLIENTID=0,\"k214fOqXdly.esp8266_2|securemode=2\\,signmethod=hmacsha256\\,timestamp=1743506486450|\""
#define MQTT_CONN_CMD         "AT+MQTTCONN=0,\"" MQTT_HOST "\"," MQTT_PORT ",1"

/* WiFi AT命令 */
#define WIFI_MODE_CMD         "AT+CWMODE=1"
#define WIFI_RESET_CMD        "AT+RST"
#define WIFI_CONN_CMD         "AT+CWJAP=\"" WIFI_NAME "\",\"" WIFI_PASSWORD "\""
	



extern unsigned char Property_Data[];		//数据保存数组
void ESP8266_Init(void);
unsigned char ESP8266_Re(unsigned char *ACK_AT);
void ESP8266_Send(char *property,int Data);
void ESP8266_Received(char *PRO);
u8 esp8266_send_cmd(char *cmd,char *ack,u16 waittime);
u8* esp8266_check_cmd(char *str);
#endif

