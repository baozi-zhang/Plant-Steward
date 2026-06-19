#ifndef __BH1750_H
#define __BH1750_H
#include "debug.h"

/***************引脚配置****************/
#define BH1750_GPIO_CLK      RCC_APB2Periph_GPIOB
#define BH1750_GPIO_PORT     GPIOB
#define BH1750_SCL_GPIO_PIN  GPIO_Pin_13
#define BH1750_SDA_GPIO_PIN  GPIO_Pin_12

// 替换原来基于位带的宏，改用标准 GPIO 库函数
#define IIC_SCL_HIGH()  GPIO_SetBits(BH1750_GPIO_PORT,   BH1750_SCL_GPIO_PIN)
#define IIC_SCL_LOW()   GPIO_ResetBits(BH1750_GPIO_PORT, BH1750_SCL_GPIO_PIN)
#define IIC_SDA_HIGH()  GPIO_SetBits(BH1750_GPIO_PORT,   BH1750_SDA_GPIO_PIN)
#define IIC_SDA_LOW()   GPIO_ResetBits(BH1750_GPIO_PORT, BH1750_SDA_GPIO_PIN)
#define READ_SDA        GPIO_ReadInputDataBit(BH1750_GPIO_PORT, BH1750_SDA_GPIO_PIN)

#define ADDR  0x23
#define uchar unsigned char
/*********************END**********************/

#define BHAddWrite   0x46
#define BHAddRead    0x47
#define BHPowDown    0x00
#define BHPowOn      0x01
#define BHReset      0x07
#define BHModeH1     0x10
#define BHModeH2     0x11
#define BHModeL      0x13
#define BHSigModeH   0x20
#define BHSigModeH2  0x21
#define BHSigModeL   0x23

void Single_Write_BH1750(uchar REG_Address);
void BH1750_Init(void);
void bh_data_send(u8 command);
u16  bh_data_read(void);

void BH1750_IIC_Start(void);
void BH1750_IIC_Stop(void);
void BH1750_IIC_Send_Byte(u8 txd);
u8   BH1750_IIC_Read_Byte(unsigned char ack);
u8   BH1750_IIC_Wait_Ack(void);
void BH1750_IIC_Ack(void);
void BH1750_IIC_NAck(void);

#endif
