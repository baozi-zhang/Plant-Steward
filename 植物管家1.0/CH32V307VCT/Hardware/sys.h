#ifndef __SYS_H
#define __SYS_H
#include "debug.h"

/*
 * CH32V307 GPIO 单引脚读写封装
 * CH32V307 是 RISC-V 架构，不支持 ARM Cortex-M3 的位带（Bit-Band）机制
 * 原来 PAout(n)=1 这种赋值写法依赖位带地址映射，在此芯片上无效
 * 改用标准库函数封装，行为等价
 */

static inline void _pin_set(GPIO_TypeDef *port, uint16_t pin)   { GPIO_SetBits(port, pin); }
static inline void _pin_reset(GPIO_TypeDef *port, uint16_t pin) { GPIO_ResetBits(port, pin); }
static inline uint8_t _pin_read(GPIO_TypeDef *port, uint16_t pin)
{
    return GPIO_ReadInputDataBit(port, pin);
}

// 输出：PAout_H(3) 拉高第3脚，PAout_L(3) 拉低第3脚
#define PAout_H(n)  _pin_set(GPIOA,   (uint16_t)(1<<(n)))
#define PAout_L(n)  _pin_reset(GPIOA, (uint16_t)(1<<(n)))
#define PBout_H(n)  _pin_set(GPIOB,   (uint16_t)(1<<(n)))
#define PBout_L(n)  _pin_reset(GPIOB, (uint16_t)(1<<(n)))
#define PCout_H(n)  _pin_set(GPIOC,   (uint16_t)(1<<(n)))
#define PCout_L(n)  _pin_reset(GPIOC, (uint16_t)(1<<(n)))
#define PDout_H(n)  _pin_set(GPIOD,   (uint16_t)(1<<(n)))
#define PDout_L(n)  _pin_reset(GPIOD, (uint16_t)(1<<(n)))
#define PEout_H(n)  _pin_set(GPIOE,   (uint16_t)(1<<(n)))
#define PEout_L(n)  _pin_reset(GPIOE, (uint16_t)(1<<(n)))
#define PFout_H(n)  _pin_set(GPIOF,   (uint16_t)(1<<(n)))
#define PFout_L(n)  _pin_reset(GPIOF, (uint16_t)(1<<(n)))
#define PGout_H(n)  _pin_set(GPIOG,   (uint16_t)(1<<(n)))
#define PGout_L(n)  _pin_reset(GPIOG, (uint16_t)(1<<(n)))

// 输入：PAin(3) 读取第3脚电平，返回 0 或 1
#define PAin(n)  _pin_read(GPIOA, (uint16_t)(1<<(n)))
#define PBin(n)  _pin_read(GPIOB, (uint16_t)(1<<(n)))
#define PCin(n)  _pin_read(GPIOC, (uint16_t)(1<<(n)))
#define PDin(n)  _pin_read(GPIOD, (uint16_t)(1<<(n)))
#define PEin(n)  _pin_read(GPIOE, (uint16_t)(1<<(n)))
#define PFin(n)  _pin_read(GPIOF, (uint16_t)(1<<(n)))
#define PGin(n)  _pin_read(GPIOG, (uint16_t)(1<<(n)))

// 汇编函数声明（已适配 RISC-V + GCC，实现在 sys.c）
void WFI_SET(void);       // 执行 wfi 指令，进入低功耗等待
void INTX_DISABLE(void);  // 关闭全局中断
void INTX_ENABLE(void);   // 开启全局中断
void MSR_MSP(u32 addr);   // 设置栈顶地址

#endif
