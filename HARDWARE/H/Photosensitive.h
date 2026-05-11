#include "stm32f10x.h"
#include <stdio.h>


/*全局变量声明*/
extern	uint16_t adc_value;
extern	float voltage;




void ADC1_Init(void);
uint16_t Get_ADC_Value(void);

