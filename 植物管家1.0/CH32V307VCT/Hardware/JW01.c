#include "usart.h"
#include "debug.h"
#include <stdint.h>

// 声明在 usart.c 中定义的变量（用 extern）
extern uint8_t uart4_RxPacket[6];
extern uint8_t uart4_RxFlag;

void CO2GetData(uint16_t *data)
{
    if(uart4_RxFlag == 1)
    {
        uart4_RxFlag = 0;
        *data = (uint16_t)uart4_RxPacket[1] * 256 + uart4_RxPacket[2];
    }
}

//原来是(uint16_t)uart4_RxPacket[1] * 256 + uart4_RxPacket[2];