#include "waterhigh.h"

/*****************沁芯单片机小站******************
                                        CH32V307VCT6 (RISC-V)
 * 文件        :   水位传感器.c文件
 * 版本        : V2.0
 * 日期        : 2025.1.27
 * MCU         :   CH32V307VCT6
**********************BEGIN***********************/

void WATER_Init(void)
{
#if MODE
    {
        GPIO_InitTypeDef GPIO_InitStructure = {0};

        RCC_APB2PeriphClockCmd(WATER_AO_GPIO_CLK, ENABLE);       // 开启 ADC IO端口时钟
        GPIO_InitStructure.GPIO_Pin  = WATER_AO_GPIO_PIN;         // 配置 ADC IO 为模拟输入模式
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;              // 设置为模拟输入
        GPIO_Init(WATER_AO_GPIO_PORT, &GPIO_InitStructure);        // 初始化 ADC IO

        ADCx_Init();
    }
#else
    {
        GPIO_InitTypeDef GPIO_InitStructure = {0};

        RCC_APB2PeriphClockCmd(WATER_DO_GPIO_CLK, ENABLE);        // 开启 传感器DO 的单片机对应引脚端口时钟
        GPIO_InitStructure.GPIO_Pin   = WATER_DO_GPIO_PIN;         // 配置对应 传感器DO 的单片机引脚为输入模式
        GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;             // 设置为上拉输入
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_Init(WATER_DO_GPIO_PORT, &GPIO_InitStructure);        // 初始化
    }
#endif
}

#if MODE
static uint16_t WATER_ADC_Read(void)
{
    // 使用 ADC2 独立读取，避免与 ADC1（浊度传感器）切换通道时的采样电容残留干扰
    return ADC2_GetValue(ADC_CHANNEL, ADC_SampleTime_239Cycles5);
}
#endif

uint16_t WATER_GetData(void)
{
#if MODE
    uint32_t tempData = 0;
    WATER_ADC_Read(); // 丢弃第一次读，冲掉前一通道在ADC采样电容上的残留电荷
    Delay_Ms(5);
    for (uint8_t i = 0; i < WATER_READ_TIMES; i++)
    {
        tempData += WATER_ADC_Read();
        Delay_Ms(5);
    }
    tempData /= WATER_READ_TIMES;
    return (uint16_t)tempData;

#else
    return (uint16_t)GPIO_ReadInputDataBit(WATER_DO_GPIO_PORT, WATER_DO_GPIO_PIN);
#endif
}

// 将原始ADC值映射为0-100水位百分比（分段线性校准）
// 校准点：ADC 3→0%，1200→10%，2000→50%，2200→100%
uint8_t WATER_GetLevel(uint16_t raw)
{
    if (raw <= 3)    return 0;
    if (raw >= 2200) return 100;

    if (raw < 1200)
        return (uint8_t)((uint32_t)(raw - 3) * 10 / (1200 - 3));
    else if (raw < 2000)
        return (uint8_t)(10 + (uint32_t)(raw - 1200) * 40 / (2000 - 1200));
    else
        return (uint8_t)(50 + (uint32_t)(raw - 2000) * 50 / (2200 - 2000));
}
