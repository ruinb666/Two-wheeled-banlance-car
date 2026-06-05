#ifndef __MYI2C_H
#define __MYI2C_H

void MYI2C_W_SCL(uint8_t BitValue);	

void MYI2C_W_SDA(uint8_t BitValue);

uint8_t MYI2C_R_SDA();

void MYI2C_Init(void);
void MYI2C_Start(void);
void MYI2C_Stop(void);
void MYI2C_Send_Byte(uint8_t Byte);
uint8_t MYI2C_Receive_Byte(void);

void MYI2C_SendAck(uint8_t Ackbite);
uint8_t MYI2C_ReceiveAck();


#endif
