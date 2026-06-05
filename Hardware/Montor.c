 #include "stm32f103xb.h"                  // Device header
#include "tim.h"
#include "gpio.h"

void Montor_Init(void)
{
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);	
}


void Set_PWM(uint8_t n, int8_t PWM)
{
	if(n == 1)
	{
			if (PWM >= 0)						
		 {
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_RESET);
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_SET);
				__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,PWM);
		 }
		else									
		{
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_RESET);
			__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,-PWM);
		}
	}
	else if(n == 2)
	{
		if (PWM >= 0)						
		 {
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_RESET);
				__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_2,PWM);
		 }
		else									
		{
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,GPIO_PIN_RESET);
				HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_SET);
			__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_2,-PWM);
		}
	}
	
}
