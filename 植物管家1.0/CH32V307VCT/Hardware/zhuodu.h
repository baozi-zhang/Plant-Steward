#ifndef __zhuodu_H
#define __zhuodu_H
#include "debug.h"
#include "adcx.h"
#include "math.h"

#define TS_READ_TIMES   10
#define TS_K            2047.19

#define TS_GPIO_CLK     RCC_APB2Periph_GPIOA
#define TS_GPIO_PORT    GPIOA
#define TS_GPIO_PIN     GPIO_Pin_1
#define TS_ADC_CHANNEL  ADC_Channel_1

void TS_Init(void);
float TS_GetData(void);

#endif
