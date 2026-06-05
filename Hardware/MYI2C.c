#include "stm32f103xb.h"                  // Device header
#include "gpio.h"
#include "Delay.h"

void MYI2C_W_SCL(uint8_t BitValue)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,(GPIO_PinState)BitValue);
	//Delay_us(10);
}	

void MYI2C_W_SDA(uint8_t BitValue)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_11,(GPIO_PinState)BitValue);
	//Delay_us(10);
}	

uint8_t MYI2C_R_SDA()
{
	uint8_t BitValue;
	BitValue = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_11);
	//Delay_us(10);
	return BitValue;
}


//void MYI2C_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
//	GPIO_InitTypeDef GPIO_INITSTRUCT;
//	GPIO_INITSTRUCT.GPIO_Pin  = GPIO_Pin_10 | GPIO_Pin_11;
//	GPIO_INITSTRUCT.GPIO_Mode = GPIO_Mode_Out_OD;
//	GPIO_INITSTRUCT.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB,&GPIO_INITSTRUCT);
//}

void MYI2C_Start(void)
{
	MYI2C_W_SDA(1);
	MYI2C_W_SCL(1);
	MYI2C_W_SDA(0);
	MYI2C_W_SCL(0);
}

void MYI2C_Stop(void)
{
	MYI2C_W_SDA(0);
	MYI2C_W_SCL(1);
	MYI2C_W_SDA(1);
}

void MYI2C_Send_Byte(uint8_t Byte)
{
	uint8_t i;
	for(i = 0;i<8;i++)
	{
		MYI2C_W_SDA(Byte & (0x80 >> i));
	  MYI2C_W_SCL(1);
		MYI2C_W_SCL(0);
	}
}

uint8_t MYI2C_Receive_Byte(void)
{
	uint8_t Byte = 0x00;
	uint8_t i;
	MYI2C_W_SDA(1);
	for(i = 0;i<8;i++)
	{
			MYI2C_W_SCL(1);
			if(MYI2C_R_SDA() == 1){Byte |= (0x80 >> i);}
			MYI2C_W_SCL(0);
  }
	return Byte;
}

void MYI2C_SendAck(uint8_t Ackbite)
{
	MYI2C_W_SDA(Ackbite);
	MYI2C_W_SCL(1);
	MYI2C_W_SCL(0);
}

uint8_t MYI2C_ReceiveAck()
{
	uint8_t ReceiveAck;
	MYI2C_W_SDA(1);
	MYI2C_W_SCL(1);
	ReceiveAck = MYI2C_R_SDA();
	MYI2C_W_SCL(0);
	return ReceiveAck;
}
