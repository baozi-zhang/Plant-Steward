#ifndef __TOUCH_H
#define __TOUCH_H

#include "debug.h"

// ´¥ÃþÄ£¿é1Òý½Å¶¨Òå£¨PB3£©
#define TOUCH1_GPIO_PORT    GPIOB
#define TOUCH1_GPIO_PIN     GPIO_Pin_3
#define TOUCH1_GPIO_CLK     RCC_APB2Periph_GPIOB

// ´¥ÃþÄ£¿é2Òý½Å¶¨Òå£¨PB4£©
#define TOUCH2_GPIO_PORT    GPIOB
#define TOUCH2_GPIO_PIN     GPIO_Pin_4
#define TOUCH2_GPIO_CLK     RCC_APB2Periph_GPIOB

// ¶ÁÈ¡´¥Ãþ×´Ì¬ºê
#define TOUCH1_READ()       GPIO_ReadInputDataBit(TOUCH1_GPIO_PORT, TOUCH1_GPIO_PIN)
#define TOUCH2_READ()       GPIO_ReadInputDataBit(TOUCH2_GPIO_PORT, TOUCH2_GPIO_PIN)

// ´¥Ãþ×´Ì¬
typedef enum {
    TOUCH_RELEASED = 0,
    TOUCH_PRESSED  = 1
} TouchState_t;

// ´¥ÃþÄ£¿é±àºÅ
typedef enum {
    TOUCH_MODULE_1 = 1,
    TOUCH_MODULE_2 = 2
} TouchModule_t;

void Touch_Init(void);
TouchState_t Touch_GetState(TouchModule_t module);
uint8_t Touch_IsPressed(TouchModule_t module);

#endif