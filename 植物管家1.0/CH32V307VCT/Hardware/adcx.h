#ifndef _ADCX_H_
#define _ADCX_H_
#include "debug.h"

void ADCx_Init(void);   // 同时初始化ADC1和ADC2
u16 ADC1_GetValue(uint8_t ADC_Channel, uint8_t ADC_SampleTime);
u16 ADC2_GetValue(uint8_t ADC_Channel, uint8_t ADC_SampleTime);

#endif
