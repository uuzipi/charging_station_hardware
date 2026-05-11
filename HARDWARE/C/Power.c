#include "power.h"

#include "stm32f10x.h"

// 初始化PB12, PB13, PB14, PB15为推挽输出模式
void GPIO_Config(void) {
    GPIO_InitTypeDef GPIO_InitStruct;

    // 使能GPIOB的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置PB12, PB13, PB14, PB15为推挽输出模式
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15; // 配置多个引脚
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  // 推挽输出模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz; // 设置GPIO输出速度为50MHz
    GPIO_Init(GPIOB, &GPIO_InitStruct);  // 初始化GPIOB
}

// 设置PB12, PB13, PB14, PB15输出高电平（3.3V）
void Set_GPIO_High(void) {
    GPIO_SetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);
}

// 设置PB12, PB13, PB14, PB15输出低电平（0V）
void Set_GPIO_Low(void) {
    GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15);
}
