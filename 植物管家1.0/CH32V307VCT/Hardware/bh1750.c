#include "bh1750.h"
#include "debug.h"

typedef unsigned char BYTE;

// SDA 切换为推挽输出
void SDA_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStructer;
    GPIO_InitStructer.GPIO_Pin   = BH1750_SDA_GPIO_PIN;
    GPIO_InitStructer.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructer.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_Init(BH1750_GPIO_PORT, &GPIO_InitStructer);
}

// SDA 切换为上拉输入
void SDA_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStructer;
    GPIO_InitStructer.GPIO_Pin   = BH1750_SDA_GPIO_PIN;
    GPIO_InitStructer.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructer.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(BH1750_GPIO_PORT, &GPIO_InitStructer);
}

void BH1750_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    RCC_APB2PeriphClockCmd(BH1750_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = BH1750_SCL_GPIO_PIN | BH1750_SDA_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BH1750_GPIO_PORT, &GPIO_InitStructure);
    GPIO_SetBits(BH1750_GPIO_PORT, BH1750_SCL_GPIO_PIN | BH1750_SDA_GPIO_PIN);

    bh_data_send(BHPowOn);
    bh_data_send(BHReset);
    bh_data_send(BHModeH2);
}

void BH1750_IIC_Start(void)
{
    SDA_OUT();
    IIC_SDA_HIGH();
    IIC_SCL_HIGH();
    Delay_Us(4);
    IIC_SDA_LOW();
    Delay_Us(4);
    IIC_SCL_LOW();
}

void BH1750_IIC_Stop(void)
{
    SDA_OUT();
    IIC_SCL_LOW();
    IIC_SDA_LOW();
    Delay_Us(4);
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
    Delay_Us(4);
}

u8 BH1750_IIC_Wait_Ack(void)
{
    u8 ucErrTime = 0;
    SDA_IN();
    IIC_SDA_HIGH();
    Delay_Us(1);
    IIC_SCL_HIGH();
    Delay_Us(1);
    while(READ_SDA)
    {
        ucErrTime++;
        if(ucErrTime > 250)
        {
            BH1750_IIC_Stop();
            return 1;
        }
    }
    IIC_SCL_LOW();
    return 0;
}

void BH1750_IIC_Ack(void)
{
    IIC_SCL_LOW();
    SDA_OUT();
    IIC_SDA_LOW();
    Delay_Us(2);
    IIC_SCL_HIGH();
    Delay_Us(2);
    IIC_SCL_LOW();
}

void BH1750_IIC_NAck(void)
{
    IIC_SCL_LOW();
    SDA_OUT();
    IIC_SDA_HIGH();
    Delay_Us(2);
    IIC_SCL_HIGH();
    Delay_Us(2);
    IIC_SCL_LOW();
}

void BH1750_IIC_Send_Byte(u8 txd)
{
    u8 t;
    SDA_OUT();
    IIC_SCL_LOW();
    for(t = 0; t < 8; t++)
    {
        if((txd & 0x80) >> 7)
            IIC_SDA_HIGH();
        else
            IIC_SDA_LOW();
        txd <<= 1;
        Delay_Us(2);
        IIC_SCL_HIGH();
        Delay_Us(2);
        IIC_SCL_LOW();
        Delay_Us(2);
    }
}

u8 BH1750_IIC_Read_Byte(unsigned char ack)
{
    unsigned char i, receive = 0;
    SDA_IN();
    for(i = 0; i < 8; i++)
    {
        IIC_SCL_LOW();
        Delay_Us(2);
        IIC_SCL_HIGH();
        receive <<= 1;
        if(READ_SDA) receive++;
        Delay_Us(1);
    }
    if(!ack)
        BH1750_IIC_NAck();
    else
        BH1750_IIC_Ack();
    return receive;
}

void bh_data_send(u8 command)
{
    do {
        BH1750_IIC_Start();
        BH1750_IIC_Send_Byte(BHAddWrite);
    } while(BH1750_IIC_Wait_Ack());
    BH1750_IIC_Send_Byte(command);
    BH1750_IIC_Wait_Ack();
    BH1750_IIC_Stop();
}

u16 bh_data_read(void)
{
    u16 buf;
    bh_data_send(BHModeH2);   // 触发一次测量
    Delay_Ms(180);             // 等待测量完成（高分辨率模式需要 120ms）

    BH1750_IIC_Start();
    BH1750_IIC_Send_Byte(BHAddRead);
    BH1750_IIC_Wait_Ack();
    buf  = BH1750_IIC_Read_Byte(1);
    buf  = buf << 8;
    buf += 0x00ff & BH1750_IIC_Read_Byte(0);
    BH1750_IIC_Stop();

    return buf / 2;   // BHModeH2 分辨率 0.5lx，除以2得到实际 lux
}
