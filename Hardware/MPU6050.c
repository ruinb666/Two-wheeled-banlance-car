#include "stm32f103xb.h"                  // Device header
#include "MYI2C.h"
#include "mpu6050_Reg.h"
void MPU6050_Writereg(uint8_t regaddress,uint8_t data)
{
	MYI2C_Start();
	MYI2C_Send_Byte(0xD0);
	MYI2C_ReceiveAck();
	MYI2C_Send_Byte(regaddress);
	MYI2C_ReceiveAck();
	MYI2C_Send_Byte(data);
	MYI2C_ReceiveAck();
	MYI2C_Stop();
}

uint8_t MPU6050_ReadReg(uint8_t ReadADDress)
{
	uint8_t data;
	MYI2C_Start();
	MYI2C_Send_Byte(0xD0);
	MYI2C_ReceiveAck();
	MYI2C_Send_Byte(ReadADDress);
	MYI2C_ReceiveAck();
	
	MYI2C_Start();
	MYI2C_Send_Byte(0xD0 | 0x01);
	MYI2C_ReceiveAck();
	data = MYI2C_Receive_Byte();
	MYI2C_SendAck(1);
	MYI2C_Stop();
	
	return data;
}

void MPU6050_ReadRegs(uint8_t ReadADDress,uint8_t* MyArr,uint8_t Length)
{
	uint8_t i;
	MYI2C_Start();
	MYI2C_Send_Byte(0xD0);
	MYI2C_ReceiveAck();
	MYI2C_Send_Byte(ReadADDress);
	MYI2C_ReceiveAck();
	
	MYI2C_Start();
	MYI2C_Send_Byte(0xD0 | 0x01);
	MYI2C_ReceiveAck();
	for(i = 0;i<Length;i++)
	{
		MyArr[i] = MYI2C_Receive_Byte();
		if(i < Length - 1)
		{
			MYI2C_SendAck(0);
		}
		else
		{
			MYI2C_SendAck(1);
		}
		
	}
		
	MYI2C_Stop();
}

void MPU6050_Init(void)
{
	//MYI2C_Init();
	MPU6050_Writereg(MPU6050_PWR_MGMT_1,0x01);//接触睡眠 选择X轴时钟
	MPU6050_Writereg(MPU6050_PWR_MGMT_2,0x00);//6轴无睡眠
	MPU6050_Writereg(MPU6050_SMPLRT_DIV,0x07);//10分频
	MPU6050_Writereg(MPU6050_CONFIG,0x00);//滤波参数最大
	MPU6050_Writereg(MPU6050_GYRO_CONFIG,0x18);//量程最大
	MPU6050_Writereg(MPU6050_ACCEL_CONFIG,0x18);//

}

void MPU6050_Getdata(int16_t* AccX,int16_t* AccY,int16_t* AccZ
											,int16_t* GyroX,int16_t* GyroY,int16_t* GyroZ)
{
	uint8_t Myarr[14];
	
	MPU6050_ReadRegs(MPU6050_ACCEL_XOUT_H,Myarr,14);
	
	*AccX = (Myarr[0] << 8) | Myarr[1];
	*AccY = (Myarr[2] << 8) | Myarr[3];
	*AccZ = (Myarr[4] << 8) | Myarr[5];	
	
	*GyroX = (Myarr[8] << 8) | Myarr[9];
	*GyroY = (Myarr[10] << 8) | Myarr[11];
	*GyroZ = (Myarr[12] << 8) | Myarr[13];	
}
