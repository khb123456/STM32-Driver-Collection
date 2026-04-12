#ifndef __MYI2C_H
#define __MYI2C_H

#include "stm32f1xx_hal.h"

#define SCL_PIN  GPIO_PIN_8
#define SCL_PORT GPIOB
#define SDA_PIN  GPIO_PIN_9
#define SDA_PORT GPIOB

void HAL_Delay_us(uint32_t us);

void IIC_W_SCL(uint8_t BitValue);
void IIC_W_SDA(uint8_t BitValue);
uint8_t IIC_R_SDA(void);
void IIC_Init(void);
void IIC_Start(void);
void IIC_Stop(void);
void IIC_SendByte(uint8_t Byte);
uint8_t IIC_ReceiveByte(void);
void IIC_SendAck(uint8_t AckBit);
uint8_t IIC_ReceiveAck(void);

#endif

