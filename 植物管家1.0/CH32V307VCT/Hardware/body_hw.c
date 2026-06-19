#include "body_hw.h"

/**
 * @brief  人体红外传感器GPIO初始化
 * @param  无
 * @retval 无
 */
void BODY_HW_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    
    // 使能GPIO时钟
    RCC_APB2PeriphClockCmd(BODY_HW_GPIO_CLK, ENABLE);
    
    // 配置GPIO引脚为下拉输入模式
    GPIO_InitStructure.GPIO_Pin = BODY_HW_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;  // 下拉输入
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    GPIO_Init(BODY_HW_GPIO_PORT, &GPIO_InitStructure);
    
    printf("HCSR501 Body Sensor Init OK\r\n");
}

/**
 * @brief  读取人体红外传感器状态
 * @param  无
 * @retval 0-无人体检测, 1-检测到人体
 */
uint16_t BODY_HW_GetData(void)
{
    uint16_t tempData;
    
    // 读取GPIO输入电平
    tempData = GPIO_ReadInputDataBit(BODY_HW_GPIO_PORT, BODY_HW_GPIO_PIN);
    
    return tempData;
}

/**
 * @brief  判断是否检测到人体（带去抖动）
 * @param  无
 * @retval 0-无人体, 1-检测到人体
 */
uint8_t BODY_HW_Detect(void)
{
    static uint8_t last_state = 0;
    uint8_t current_state;
    
    current_state = (uint8_t)BODY_HW_GetData();
    
    // 状态变化时打印日志
    if(current_state != last_state)
    {
        if(current_state == 1)
            printf("Body detected!\r\n");
        else
            printf("Body disappeared\r\n");
        
        last_state = current_state;
    }
    
    return current_state;
}