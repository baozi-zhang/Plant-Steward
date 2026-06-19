#include "usart.h"
#include "debug.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

/* =========================================================
 *  USART1 �� ����
 *  ���ţ�PA9(TX)  PA10(RX)
 * ========================================================= */
#define USART1_REC_LEN  200

uint8_t  USART1_RX_BUF[USART1_REC_LEN];
uint16_t USART1_RX_STA = 0;

void Usart1_Init(unsigned int baud)
{
    GPIO_InitTypeDef  GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};
    NVIC_InitTypeDef  NVIC_InitStructure  = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = baud;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
    USART_ClearFlag(USART1, USART_FLAG_TC);
}

void USART1_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void USART1_IRQHandler(void)
{
    uint8_t Res;
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        Res = USART_ReceiveData(USART1);
        if((USART1_RX_STA & 0x8000) == 0)
        {
            if(USART1_RX_STA & 0x4000)
            {
                if(Res != 0x0a) USART1_RX_STA = 0;
                else            USART1_RX_STA |= 0x8000;
            }
            else
            {
                if(Res == 0x0d) USART1_RX_STA |= 0x4000;
                else
                {
                    USART1_RX_BUF[USART1_RX_STA & 0x3FFF] = Res;
                    USART1_RX_STA++;
                    if(USART1_RX_STA > (USART1_REC_LEN - 1)) USART1_RX_STA = 0;
                }
            }
        }
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}


/* =========================================================
 *  UART4 �� JW01 ������̼������
 *  ���ţ�PC10(TX)  PC11(RX) A��RX
 *  �����ʣ�9600
 * ========================================================= */
uint8_t  uart4_RxPacket[6];//�Ĺ���ԭ����6�������ط�Ҫ��
uint8_t  uart4_RxFlag   = 0;
static uint8_t uart4_RxState = 0;
static uint8_t uart4_pRx     = 0;

void Uart4_Init(unsigned int baud)
{
    GPIO_InitTypeDef  GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};
    NVIC_InitTypeDef  NVIC_InitStructure  = {0};

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = baud;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART4, &USART_InitStructure);

    USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = UART4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(UART4, ENABLE);
    USART_ClearFlag(UART4, USART_FLAG_TC);
}

void UART4_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void UART4_IRQHandler(void)
{
    uint8_t res;
    static uint8_t RxState = 0;
    static uint8_t pRxPacket = 0;

    if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
    {
        res = USART_ReceiveData(UART4);
        switch(RxState)
        {
            case 0:
                if(res == 0x2C)
                {
                    uart4_RxPacket[pRxPacket] = res;
                    pRxPacket++;
                    RxState = 1;
                }
                else
                {
                    pRxPacket = 0;
                    RxState = 0;
                }
                break;
            case 1:
                uart4_RxPacket[pRxPacket] = res;
                pRxPacket++;
                if(pRxPacket >= 6)
                {
                    pRxPacket = 0;
                    RxState = 2;
                }
                break;
            case 2:
                if(uart4_RxPacket[5] == (uint8_t)(uart4_RxPacket[0] + uart4_RxPacket[1]
                    + uart4_RxPacket[2] + uart4_RxPacket[3] + uart4_RxPacket[4]))
                {
                    uart4_RxFlag = 1;
                }
                pRxPacket = 0;
                RxState = 0;
                break;
        }
        USART_ClearITPendingBit(UART4, USART_IT_RXNE);
    }
}



/* =========================================================
 *  UART8 �� ������
 *  ���ţ�PC4(TX)  PC5(RX)
 * ========================================================= */
void Uart8_Init(u32 bound)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef  NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART8, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = UART8_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_InitStructure.USART_BaudRate            = bound;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;  // �շ�
    USART_Init(UART8, &USART_InitStructure);

    USART_ITConfig(UART8, USART_IT_RXNE, ENABLE);
    USART_Cmd(UART8, ENABLE);
    USART_ClearFlag(UART8, USART_FLAG_TC);
}



/* =========================================================
 *  UART6 �� ESP01S
 *  ���ţ�PC0(TX)  PC1(RX)
 * ========================================================= */
void Usart6_Init(unsigned int baud)
{
    GPIO_InitTypeDef  GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};
    NVIC_InitTypeDef  NVIC_InitStructure  = {0};

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART6, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = baud;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(UART6, &USART_InitStructure);

    USART_ITConfig(UART6, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = UART6_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(UART6, ENABLE);
    USART_ClearFlag(UART6, USART_FLAG_TC);
}


/* =========================================================
 *  �������ͺ���
 * ========================================================= */
void Usart_SendString(USART_TypeDef *USARTx, unsigned char *str, unsigned short len)
{
    unsigned short count = 0;
    for(; count < len; count++)
    {
        USART_SendData(USARTx, *str++);
        while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
    }
    while(USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET);
}

void UsartPrintf(USART_TypeDef *USARTx, char *fmt, ...)
{
    unsigned char UsartPrintfBuf[296];
    va_list ap;
    unsigned char *pStr = UsartPrintfBuf;

    va_start(ap, fmt);
    vsnprintf((char *)UsartPrintfBuf, sizeof(UsartPrintfBuf), fmt, ap);
    va_end(ap);

    while(*pStr != 0)
    {
        USART_SendData(USARTx, *pStr++);
        while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
    }
    while(USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET);
}

/* =========================================================
 *  ������ר�÷��ͺ������ı� + 0xFF 0xFF 0xFF ��������
 * ========================================================= */
void HMI_SendRaw(USART_TypeDef *USARTx, char *textbuf, uint16_t textlen)
{
    uint8_t end[3] = {0xFF, 0xFF, 0xFF};
    Usart_SendString(USARTx, (unsigned char*)textbuf, textlen);
    Usart_SendString(USARTx, end, 3);
}

/* =========================================================
 *  UART8 ���ջ��壨�������������ݣ�
 * ========================================================= */
#define UART8_REC_LEN  64

volatile u8  UART8_RX_BUF[UART8_REC_LEN];
volatile u8  UART8_RX_CNT = 0;
volatile u8  UART8_RX_FLAG = 0;   // 1=收到一帧串口数据（FF FF FF为尾部）



void UART8_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void UART8_IRQHandler(void)
{
    u8 res;
    if(USART_GetITStatus(UART8, USART_IT_RXNE) != RESET)
    {
        res = USART_ReceiveData(UART8);

        // 只有收到合法指令字节才置FLAG，屏幕ACK等杂字节全部丢弃
        if(UART8_RX_FLAG == 0)
        {
            if(res == '1' || res == '2' || res == '6' || res == '9')
            {
                UART8_RX_BUF[0] = res;
                UART8_RX_CNT    = 1;
                UART8_RX_FLAG   = 1;
            }
        }
        USART_ClearITPendingBit(UART8, USART_IT_RXNE);
    }
}

