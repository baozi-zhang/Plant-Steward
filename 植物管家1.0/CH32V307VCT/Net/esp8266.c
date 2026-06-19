#include "debug.h"
#include "usart.h"
#include "esp8266.h"
#include <string.h>
#include <stdio.h>

#define ESP8266_WIFI_INFO   "AT+CWJAP=\"LAPTOP-5LC59QIP7299\",\"8K7@x061\"\r\n"
#define ESP8266_ONENET_INFO "AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n"

// ESP8266 通过 UART6 通信，调试信息通过 USART1（printf）输出到电脑
unsigned char esp8266_buf[128];
unsigned short esp8266_cnt = 0, esp8266_cntPre = 0;

void ESP8266_Clear(void)
{
    memset(esp8266_buf, 0, sizeof(esp8266_buf));
    esp8266_cnt = 0;
}

_Bool ESP8266_WaitRecive(void)
{
    if(esp8266_cnt == 0)
        return REV_WAIT;

    if(esp8266_cnt == esp8266_cntPre)
    {
        esp8266_cnt = 0;
        return REV_OK;
    }

    esp8266_cntPre = esp8266_cnt;
    return REV_WAIT;
}

_Bool ESP8266_SendCmd(char *cmd, char *res)
{
    unsigned char timeOut = 200;

    // 通过 UART6 发命令给 ESP8266
    Usart_SendString(UART6, (unsigned char *)cmd, strlen(cmd));

    while(timeOut--)
    {
        if(ESP8266_WaitRecive() == REV_OK)
        {
            if(strstr((const char *)esp8266_buf, res) != NULL)
            {
                ESP8266_Clear();
                return 0;
            }
        }
        Delay_Ms(10);
    }
    return 1;
}

void ESP8266_SendData(unsigned char *data, unsigned short len)
{
    char cmdBuf[200];
    ESP8266_Clear();
    sprintf(cmdBuf, "AT+CIPSEND=%d\r\n", len);
    if(!ESP8266_SendCmd(cmdBuf, ">"))
    {
        Usart_SendString(UART6, data, len);
    }
}

unsigned char *ESP8266_GetIPD(unsigned short timeOut)
{
    char *ptrIPD = NULL;
    do
    {
        if(ESP8266_WaitRecive() == REV_OK)
        {
            ptrIPD = strstr((char *)esp8266_buf, "IPD,");
            if(ptrIPD != NULL)
            {
                ptrIPD = strchr(ptrIPD, ':');
                if(ptrIPD != NULL)
                {
                    ptrIPD++;
                    return (unsigned char *)ptrIPD;
                }
                else
                    return NULL;
            }
        }
        Delay_Ms(5);
    } while(timeOut--);

    return NULL;
}

void ESP8266_Init(void)
{
    GPIO_InitTypeDef GPIO_Initure = {0};

    // 初始化 UART6（PC0=TX, PC1=RX），用于和 ESP8266 通信
    Usart6_Init(115200);

    // ESP8266 复位引脚 PA0
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_Initure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_Initure.GPIO_Pin   = GPIO_Pin_0;
    GPIO_Initure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_Initure);

    GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_RESET);
    Delay_Ms(250);
    GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);
    Delay_Ms(500);

    ESP8266_Clear();

    // 调试信息通过 printf 输出到电脑（USART1，需在 main 里先调用 USART_Printf_Init）
    printf("1. AT\r\n");
    while(ESP8266_SendCmd("AT\r\n", "OK"))
        Delay_Ms(500);

    printf("2. CWMODE\r\n");
    while(ESP8266_SendCmd("AT+CWMODE=1\r\n", "OK"))
        Delay_Ms(500);

    printf("3. CWJAP\r\n");
    while(ESP8266_SendCmd(ESP8266_WIFI_INFO, "GOT IP"))
        Delay_Ms(500);

    printf("4. CIPSTART\r\n");
    while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))
        Delay_Ms(500);

    printf("5. ESP8266 Init OK\r\n");
}

// UART6 接收中断，接收 ESP8266 返回的数据存入缓冲区，中断函数不需要在 main.c 里主动调用，只要满足条件，它会被硬件自动调用。
void UART6_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void UART6_IRQHandler(void)
{
    if(USART_GetITStatus(UART6, USART_IT_RXNE) != RESET)
    {
        if(esp8266_cnt >= sizeof(esp8266_buf)) esp8266_cnt = 0;
        esp8266_buf[esp8266_cnt++] = USART_ReceiveData(UART6);
        USART_ClearFlag(UART6, USART_FLAG_RXNE);
    }
}
