#include "zhuodu.h"
#include "debug.h"

void TS_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(TS_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin  = TS_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(TS_GPIO_PORT, &GPIO_InitStructure);

    ADCx_Init();  // 同时初始化ADC1和ADC2
}

uint16_t TS_ADC_Read(void)
{
    return ADC1_GetValue(TS_ADC_CHANNEL, ADC_SampleTime_55Cycles5);
}

float TS_GetData(void)
{
    float tempData = 0;
    float TS_DAT;

    for(uint8_t i = 0; i < TS_READ_TIMES; i++)
    {
        tempData += TS_ADC_Read();
        Delay_Ms(5);
    }
    tempData /= TS_READ_TIMES;

    TS_DAT = (tempData / 4096.0f) * 3.3f;
    TS_DAT = -865.68f * TS_DAT + TS_K;

    if(TS_DAT < 35) TS_DAT = 0;

    return TS_DAT;
}
