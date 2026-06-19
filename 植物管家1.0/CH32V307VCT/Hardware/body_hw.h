#ifndef __BODY_HW_H
#define __BODY_HW_H

#include "debug.h"

/*****************引脚配置****************/
// 根据你的实际硬件连接修改以下引脚定义
#define BODY_HW_GPIO_CLK      RCC_APB2Periph_GPIOB
#define BODY_HW_GPIO_PORT     GPIOB
#define BODY_HW_GPIO_PIN      GPIO_Pin_1

/*********************END**********************/

// 函数声明
void BODY_HW_Init(void);
uint16_t BODY_HW_GetData(void);
uint8_t BODY_HW_Detect(void);

#endif