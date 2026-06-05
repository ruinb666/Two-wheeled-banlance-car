#include "stm32f103xb.h"                  // Device header
#include "tim.h"


void Encoder_Init(void)
{
	HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_1);
	HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_2);
	HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_1);
	HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_2);
}

int16_t Encoder_GetL(void)
{
	int16_t temp = 0;
	temp = __HAL_TIM_GET_COUNTER(&htim3);
	__HAL_TIM_SET_COUNTER(&htim3,0);
	return temp;
}

int16_t Encoder_GetR(void)
{
	int16_t temp = 0;
	temp = __HAL_TIM_GET_COUNTER(&htim4);
	__HAL_TIM_SET_COUNTER(&htim4,0);
	return temp;
}
