#include "tim.h"

uint32_t AD_Temp[4];

void AD_Init(void)
{
	HAL_ADCEx_Calibration_Start(&hadc2);
}

void AD_GetValue(float* AD_Val)
{
	for(uint8_t i = 0;i<=3;i++)
	{
		 HAL_ADC_Start(&hadc2);
		if(HAL_ADC_PollForConversion(&hadc2, 10) == HAL_OK)
		{
			AD_Temp[i] = HAL_ADC_GetValue(&hadc2);
			AD_Val[i] = AD_Temp[i];
		}
	}
}
