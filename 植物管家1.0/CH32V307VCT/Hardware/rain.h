#ifndef __RAIN_H
#define __RAIN_H

#include "debug.h"

#define MODE    1

#define RAIN_DO_GPIO_PORT    GPIOB
#define RAIN_DO_GPIO_PIN     GPIO_Pin_0
#define RAIN_DO_GPIO_CLK     RCC_APB2Periph_GPIOB

#define RAIN_AO_GPIO_PORT    GPIOA
#define RAIN_AO_GPIO_PIN     GPIO_Pin_4
#define RAIN_AO_GPIO_CLK     RCC_APB2Periph_GPIOA
#define ADC_CHANNEL          ADC_Channel_4

#define RAIN_READ_TIMES      5

void     RAIN_Init(void);
uint16_t RAIN_GetData(void);

#endif
