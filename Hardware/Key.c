#include "gpio.h"

uint8_t Key_num;

uint8_t Key_GetState()
{
	if(HAL_GPIO_ReadPin(GPIOB,K1_Pin) == RESET)
	{
		return 1;
	}
	if(HAL_GPIO_ReadPin(GPIOB,K2_Pin) == RESET)
	{
		return 2;
	}
	if(HAL_GPIO_ReadPin(GPIOA,K3_Pin) == RESET)
	{
		return 3;
	}
	if(HAL_GPIO_ReadPin(GPIOA,K4_Pin) == RESET)
	{
		return 4;
	}
	return 0;
}

void Key_Tick(void)
{
	static uint8_t count;
	static uint8_t currState,prevState;
	count++;
	if(count >= 20)
	{
		count = 0;
		prevState = currState;
		currState = Key_GetState();
		if(currState != 0 && prevState == 0)
		{
			Key_num = currState;
		}
	}
}

uint8_t Key_Getnum(void)
{
	uint8_t temp;
	if(Key_num)
	{
		temp = Key_num;
		Key_num = 0;
		return temp;
	}
	return 0;
}


