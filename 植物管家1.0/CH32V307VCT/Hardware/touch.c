#include "touch.h"

/* GPIO_Remap_SWJ_JTAGDisable: disable JTAG-DP, keep SW-DP (PA13/PA14) for WCH-Link.
 * WCH SDK only defines GPIO_Remap_SWJ_Disable; this value follows the same
 * encoding (0x003 prefix + SWJ_CFG field) and matches AFIO_PCFR1_SWJ_CFG_JTAGDISABLE. */
#ifndef GPIO_Remap_SWJ_JTAGDisable
#define GPIO_Remap_SWJ_JTAGDisable  ((uint32_t)0x00300200)
#endif

/**
 * @brief  TTP223 ����������ʼ������
 * @param  ��
 * @retval ��
 * @note   ����ģ��1��ӦPB3������ģ��2��ӦPB4
 */
void Touch_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 禁用JTAG（释放PB3/PB4/PA15为GPIO），保留SWD(PA13/PA14)供WCH-Link调试/烧录使用
    // 注意：必须用JTAGDisable而非SWJ_Disable，后者会连SWD也禁掉导致无法烧录
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

    // ʹ��GPIOBʱ��
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // ����PB3 ����ģ��1Ϊ��������ģʽ
    GPIO_InitStructure.GPIO_Pin  = TOUCH1_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(TOUCH1_GPIO_PORT, &GPIO_InitStructure);
    
    // ����PB4 ����ģ��2Ϊ��������ģʽ
    GPIO_InitStructure.GPIO_Pin  = TOUCH2_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(TOUCH2_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief  ��ȡָ������ģ���״̬
 * @param  module: ����ģ���ţ�TOUCH_MODULE_1 �� TOUCH_MODULE_2
 * @retval TOUCH_PRESSED: ��������
 *         TOUCH_RELEASED: �����ɿ�
 */
TouchState_t Touch_GetState(TouchModule_t module)
{
    if(module == TOUCH_MODULE_1)
    {
        if(TOUCH1_READ() == Bit_SET)
            return TOUCH_PRESSED;
        else
            return TOUCH_RELEASED;
    }
    else if(module == TOUCH_MODULE_2)
    {
        if(TOUCH2_READ() == Bit_SET)
            return TOUCH_PRESSED;
        else
            return TOUCH_RELEASED;
    }
    
    return TOUCH_RELEASED;
}

/**
 * @brief  ��ⴥ��ģ���Ƿ񱻰���
 * @param  module: ����ģ���ţ�TOUCH_MODULE_1 �� TOUCH_MODULE_2
 * @retval 1: ��������  0: �����ɿ�
 */
uint8_t Touch_IsPressed(TouchModule_t module)
{
    if(module == TOUCH_MODULE_1)
    {
        return (TOUCH1_READ() == Bit_SET) ? 1 : 0;
    }
    else if(module == TOUCH_MODULE_2)
    {
        return (TOUCH2_READ() == Bit_SET) ? 1 : 0;
    }
    
    return 0;
}