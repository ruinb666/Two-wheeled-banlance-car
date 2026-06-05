#ifndef __MPU6050_H
#define __MPU6050_H

void MPU6050_Writereg(uint8_t regaddress,uint8_t data);

uint8_t MPU6050_ReadReg(uint8_t ReadADDress);

void MPU6050_Init(void);

void MPU6050_Getdata(int16_t* AccX,int16_t* AccY,int16_t* AccZ
											,int16_t* GyroX,int16_t* GyroY,int16_t* GyroZ);
#endif
