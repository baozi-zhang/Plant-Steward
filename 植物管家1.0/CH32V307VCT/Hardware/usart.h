#ifndef _USART_H_
#define _USART_H_

#include "debug.h"
#include <stdint.h>

#define USART_DEBUG  UART6   // ���Դ�ӡ��ʹ�õĴ���
#define UART8_REC_LEN 64
// �ⲿ�ɷ��ʵ� UART4 �������� JW01.c ʹ�ã�
extern uint8_t uart4_RxPacket[6];
extern uint8_t uart4_RxFlag;
extern volatile u8 UART8_RX_BUF[64];
extern volatile u8 UART8_RX_CNT;
extern volatile u8 UART8_RX_FLAG;

void Usart1_Init(unsigned int baud);//�͵���ͨ��
void Uart8_Init(u32 bound);//�ʹ�����ͨ��
void Usart6_Init(unsigned int baud); //��esp01sͨ��
void Uart4_Init(unsigned int baud);  // UART4��JW01 ������̼��������9600bps��PC10/PC11

void Usart_SendString(USART_TypeDef *USARTx, unsigned char *str, unsigned short len);
void UsartPrintf(USART_TypeDef *USARTx, char *fmt, ...);
void HMI_SendRaw(USART_TypeDef *USARTx, char *textbuf, uint16_t textlen);

#endif
