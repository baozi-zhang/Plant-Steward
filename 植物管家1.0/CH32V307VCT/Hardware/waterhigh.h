#ifndef __WATER_H
#define __WATER_H
#include "debug.h"
#include "adcx.h"
#include "math.h"

/*****************沁芯单片机小站******************
                                        CH32V307VCT6 (RISC-V)
 * 文件        :   水位传感器.h文件
 * 版本        : V2.0
 * 日期        : 2025.1.27
 * MCU         :   CH32V307VCT6
 * 接口        :   见下面宏定义
**********************BEGIN***********************/

#define WATER_READ_TIMES    10  // WATER传感器ADC循环读取次数

// 模式选择
// 模拟AO: 1
// 数字DO: 0
#define MODE    1

/***************根据自己需求修改******************/
// WATER GPIO宏定义
#if MODE
#define WATER_AO_GPIO_CLK       RCC_APB2Periph_GPIOA
#define WATER_AO_GPIO_PORT      GPIOA
#define WATER_AO_GPIO_PIN       GPIO_Pin_2
#define ADC_CHANNEL             ADC_Channel_2  // ADC2 通道宏定义，PA2 同时接 ADC1/ADC2，硬件无需改动

#else
#define WATER_DO_GPIO_CLK       RCC_APB2Periph_GPIOA
#define WATER_DO_GPIO_PORT      GPIOA
#define WATER_DO_GPIO_PIN       GPIO_Pin_1

#endif
/*********************END**********************/

#define WATER_OVER_THRESHOLD    2100  // 水位报警阈值

void WATER_Init(void);
uint16_t WATER_GetData(void);
uint8_t WATER_GetLevel(uint16_t raw);

#endif /* __WATER_H */
