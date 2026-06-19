#include "adcx.h"

static void ADC_InitUnit(ADC_TypeDef *ADCx, uint32_t clk)
{
    RCC_APB2PeriphClockCmd(clk, ENABLE);

    ADC_InitTypeDef ADC_InitStructure = {0};
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;
    ADC_InitStructure.ADC_NbrOfChannel       = 1;
    ADC_Init(ADCx, &ADC_InitStructure);

    ADC_Cmd(ADCx, ENABLE);

    ADC_ResetCalibration(ADCx);
    while(ADC_GetResetCalibrationStatus(ADCx) == SET);
    ADC_StartCalibration(ADCx);
    while(ADC_GetCalibrationStatus(ADCx) == SET);
}

void ADCx_Init(void)
{
    ADC_InitUnit(ADC1, RCC_APB2Periph_ADC1);
    ADC_InitUnit(ADC2, RCC_APB2Periph_ADC2);
}

u16 ADC1_GetValue(uint8_t ADC_Channel, uint8_t ADC_SampleTime)
{
    ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime);
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
    return ADC_GetConversionValue(ADC1);
}

u16 ADC2_GetValue(uint8_t ADC_Channel, uint8_t ADC_SampleTime)
{
    ADC_RegularChannelConfig(ADC2, ADC_Channel, 1, ADC_SampleTime);
    ADC_SoftwareStartConvCmd(ADC2, ENABLE);
    while(ADC_GetFlagStatus(ADC2, ADC_FLAG_EOC) == RESET);
    return ADC_GetConversionValue(ADC2);
}
