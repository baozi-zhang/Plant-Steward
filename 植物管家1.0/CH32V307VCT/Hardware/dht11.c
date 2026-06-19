#include "dht11.h"
#include "debug.h"

static void DHT11_SetOutput(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Pin   = DHT11_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);
}

static void DHT11_SetInput(void) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Pin  = DHT11_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);
}

void DHT11_Init(void) {
    RCC_APB2PeriphClockCmd(DHT11_RCC, ENABLE);
    DHT11_SetOutput();
    GPIO_SetBits(DHT11_PORT, DHT11_PIN);
    Delay_Ms(100);
}

static uint8_t DHT11_StartSignal(void) {
    uint8_t timeout = 0;

    DHT11_SetOutput();
    GPIO_ResetBits(DHT11_PORT, DHT11_PIN);
    Delay_Ms(20);

    GPIO_SetBits(DHT11_PORT, DHT11_PIN);
    Delay_Us(30);
    DHT11_SetInput();

    while (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) {
        timeout++;
        Delay_Us(1);
        if (timeout > 100) return 1;
    }

    timeout = 0;
    while (!GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) {
        timeout++;
        Delay_Us(1);
        if (timeout > 100) return 1;
    }

    timeout = 0;
    while (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) {
        timeout++;
        Delay_Us(1);
        if (timeout > 100) return 1;
    }

    return 0;
}

static uint8_t DHT11_ReadBit(void) {
    uint8_t timeout = 0;

    while (!GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) {
        timeout++;
        Delay_Us(1);
        if (timeout > 50) return 0;
    }

    Delay_Us(40);
    if (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)) {
        while (GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN));
        return 1;
    } else {
        return 0;
    }
}

static uint8_t DHT11_ReadByte(void) {
    uint8_t byte = 0;
    uint8_t i;
    for (i = 0; i < 8; i++) {
        byte <<= 1;
        byte |= DHT11_ReadBit();
    }
    return byte;
}

uint8_t DHT11_ReadData(DHT11_DataTypedef *data) {
    uint8_t temp[5];
    uint8_t i;

    if (DHT11_StartSignal() != 0) return 1;

    for (i = 0; i < 5; i++) {
        temp[i] = DHT11_ReadByte();
    }

    DHT11_SetOutput();
    GPIO_SetBits(DHT11_PORT, DHT11_PIN);

    if ((uint8_t)(temp[0] + temp[1] + temp[2] + temp[3]) == temp[4]) {
        data->humidity_int    = temp[0];
        data->humidity_dec    = temp[1];
        data->temperature_int = temp[2];
        data->temperature_dec = temp[3];
        data->checksum        = temp[4];
        return 0;
    } else {
        return 1;
    }
}
