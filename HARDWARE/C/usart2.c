#include "sys.h"
#include "usart2.h"
#include "stdarg.h"	 	 
#include "stdio.h"	 	 
#include "string.h"

/*继电器(11.23)*/
#include "relay.h"
#include "timer.h"
#include "OLED.h"
///*CJSON库(1.13)*/
//#include "cJSON.h"
//#include "cJSON_Utils.h"


//串口发送缓存区
__align(8) u8 USART2_TX_BUF[USART2_MAX_SEND_LEN]; 	//发送缓冲,最大USART2_MAX_SEND_LEN字节 
//串口接收缓存区
u8 USART2_RX_BUF[USART2_MAX_RECV_LEN]; 				//接收缓冲,最大USART2_MAX_RECV_LEN个字节.

//在配置模式下： timer=10ms
//通过判断接收连续2个字符之间的时间差不大于timer来决定是不是一次连续的数据.
//如果2个字符接收间隔超过timer,则认为不是1次连续数据.也就是超过timer没有接收到
//任何数据,则表示此次接收完毕.
//接收到的数据状态
//[15]:0,没有接收到数据;1,接收到了一批数据.
//[14:0]:接收到的数据长度
u16 USART2_RX_STA = 0;
//初始化IO 串口3
//pclk1:PCLK1时钟频率(Mhz)
//bound:波特率 
/*不使用Cjson会导致报错*/
void _ttywrch(int ch) {
    // 空实现，避免链接错误
}

char RECS[250];
unsigned char ii;
/*是否成功接收到启动继电器的标志*/
int relaystaRe=0;
int selectedHour = 0; // 存储 selectedHour 的变量
/*充电时间*/
int hourValue = -1; // 初始化为无效值

void usart2_init(u32 bound)
{  	 
	NVIC_InitTypeDef NVIC_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	// GPIOA时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE); //串口2时钟使能

		 //USART2_TX   PA2
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; //PA2
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
	GPIO_Init(GPIOA, &GPIO_InitStructure); //初始化PA2
   
    //USART2_RX	  PA3
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
	GPIO_Init(GPIOA, &GPIO_InitStructure);  //初始化PA3
	
	//设置中断优先级
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0 ;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
	
	   //USART2 初始化设置
	USART_InitStructure.USART_BaudRate = bound;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
  
	USART_Init(USART2, &USART_InitStructure); //初始化串口	2
  USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启中断   
	USART_Cmd(USART2, ENABLE);                    //使能串口 
  
}

#ifdef USART2_RX_EN   								//如果使能了接收
 


// USART2 中断处理函数
void USART2_IRQHandler(void)
{
    if (USART_GetITStatus(USART2, USART_IT_RXNE))
    {
        RECS[ii++] = USART_ReceiveData(USART2); // 接收字节存入缓冲区
        if ((RECS[ii - 2] == '\r') || (RECS[ii - 1] == '\n')) // 判断是否接收到完整消息
        {
            RECS[ii - 2] = '\0'; // 将回车替换为字符串结束符
            ii = 0;              // 重置索引

            // 处理小时值（例如 selectedHour01_01）
            char *hourPos = strstr(RECS, REHOUR_KEY);
            if (hourPos != NULL)
            {
                sscanf(hourPos, REHOUR_KEY "%d", &hourValue);
                if (hourValue >= 0)
                {
                    OLED_Clear();
                    OLED_ShowString(2, 1, "time:");
                    OLED_ShowNum(2, 6, hourValue, 2); // 显示小时值 (00-10)
                }
            }

            // 处理温度/继电器值（例如 Temperature02_02）
            char *tempPos = strstr(RECS, RETEMP_KEY);
            if (tempPos != NULL)
            {
                int tempValue = -1; // 初始化为无效值
                sscanf(tempPos, RETEMP_KEY "%d", &tempValue);

                if (tempValue == 1)
                {
                    OLED_ShowString(3, 1, "id:");
                    OLED_ShowNum(3, 4, 11, 2);
                    relaystaRe = 1; // 继电器开启
                }
                else if (tempValue == 0)
                {
                    OLED_ShowNum(3, 1, 00, 2);
                    relaystaRe = 0; // 继电器关闭
                    relayswitch = 0;
                    relaycnt = 0;
                }
            }
        }
    }
	
}//USART2_IRQHandler

#endif

//串口2,printf 函数
//确保一次发送数据不超过USART2_MAX_SEND_LEN字节
void u2_printf(char *fmt, ...)
{
    u16 i, j;
    va_list ap;
    va_start(ap, fmt);
    vsprintf((char *)USART2_TX_BUF, fmt, ap);
    va_end(ap);
    i = strlen((const char *)USART2_TX_BUF);                  //此次发送数据的长度,作为下面循环的长度

    for (j = 0; j < i; j++)                                   //循环发送数据
    {
        while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET); //等待上次传输完成

        USART_SendData(USART2, (uint8_t)USART2_TX_BUF[j]); 	 //发送数据到串口2
    }

}


