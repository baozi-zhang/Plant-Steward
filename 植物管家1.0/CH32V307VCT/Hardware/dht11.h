#ifndef __DHT11_H
#define __DHT11_H

#include "debug.h"

#define DHT11_PORT    GPIOA
#define DHT11_PIN     GPIO_Pin_8
#define DHT11_RCC     RCC_APB2Periph_GPIOA

typedef struct {
   uint8_t humidity_int;
   uint8_t humidity_dec;
   uint8_t temperature_int;
   uint8_t temperature_dec;
   uint8_t checksum;
} DHT11_DataTypedef;

void DHT11_Init(void);
uint8_t DHT11_ReadData(DHT11_DataTypedef *data);

#endif
