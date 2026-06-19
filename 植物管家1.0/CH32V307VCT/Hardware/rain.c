#include "rain.h"
#include "adcx.h"

void RAIN_Init(void)
{
#if MODE
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RAIN_AO_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin  = RAIN_AO_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(RAIN_AO_GPIO_PORT, &GPIO_InitStructure);

    ADCx_Init();  // ADC1��ADC2����ʼ������TS_Init���ѵ���Ҳû��ϵ���ظ������޺�
#else
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RAIN_DO_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin  = RAIN_DO_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(RAIN_DO_GPIO_PORT, &GPIO_InitStructure);
#endif
}

#if MODE
static uint16_t RAIN_ADC_Read(void)
{
    return ADC2_GetValue(ADC_CHANNEL, ADC_SampleTime_55Cycles5);  // ��ΪADC2
}
#endif

uint16_t RAIN_GetData(void)
{
#if MODE
    uint32_t tempData = 0;
    RAIN_ADC_Read(); // discard: flush ADC2 sampling cap residue from previous channel
    Delay_Ms(5);
    for(uint8_t i = 0; i < RAIN_READ_TIMES; i++)
    {
        tempData += RAIN_ADC_Read();
        Delay_Ms(5);
    }
    tempData /= RAIN_READ_TIMES;
    return 4095 - tempData;
#else
    return (uint16_t)!GPIO_ReadInputDataBit(RAIN_DO_GPIO_PORT, RAIN_DO_GPIO_PIN);
#endif
}
