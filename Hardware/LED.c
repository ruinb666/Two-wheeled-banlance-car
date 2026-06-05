#include "stm32f103xb.h"                  // Device header
#include "gpio.h"

void LED_ON(void)
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
}

void LED_OFF(void)
{
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
}
void LED_Turn(void)
{
	HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);
}
