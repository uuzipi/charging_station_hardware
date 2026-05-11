#include "relay.h"

void PA1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能 GPIOA 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 配置 PA1 为推挽输出，中速模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    // 推挽输出模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;    // 输出速度：中速模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;           // 配置 PA1 引脚
    GPIO_Init(GPIOA, &GPIO_InitStructure);               // 初始化 PA1 引脚
	
	
		/*保证继电器刚开始不工作*/
   	GPIO_ResetBits(GPIOA, GPIO_Pin_1);
}