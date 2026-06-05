/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include "Encoder.h"
#include "Montor.h"
#include <stdio.h>
#include "LED.h"
#include "Key.h"
#include "MPU6050.h"
#include "BlueSerial.h"
#include "PID.h"
#include "math.h"
#include "string.h"
#include "stdlib.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t Key_Num,Run_Flag;
uint8_t Count;
int16_t AX,AY,AZ,GX,GY,GZ;

PID_t Angel_PID = {
		.Kp = 3.1,
		.Ki = 0.1,
		.Kd = 3,
		.Offset = 3,
		.OutMax = 100,
		.OutMin = -100,
		.ErrorIntMax = 600,
		.ErrorIntMin = -600,
};
PID_t Speed_PID = {
		.Kp = 2,
		.Ki = 0.05,
		.Kd = 0,
		.OutMax = 20,
		.OutMin = -20 ,
		.ErrorIntMax = 100,
		.ErrorIntMin = -100,
};
PID_t Turn_PID = {
		.Kp = 3.60,
		.Ki = 3.5,
		.Kd = 0,
		.OutMax = 50,
		.OutMin = -50,
		.ErrorIntMax = 20,
		.ErrorIntMin = -20,
};
float AngelAcc;
float AngelGyroY;
float Angel_Gy_F;
int16_t PWM_L,PWM_R;
int16_t Avg_PWM,Dif_PWM;
float Avg_Speed,Dif_Speed;
float Speed_L,Speed_R;


int16_t Speed,Location;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_TIM4_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
	OLED_Init();
	Montor_Init();
	Encoder_Init();
	HAL_TIM_Base_Start_IT(&htim1);
	MPU6050_Init();
	BlueSerial_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		Key_Num = Key_Getnum();
		
		if(Run_Flag){LED_ON();}
		else{LED_OFF();}
		
		if(Key_Num == 1)
		{
			if(Run_Flag == 0)
			{
				PID_Init(&Angel_PID);
				PID_Init(&Speed_PID);
				PID_Init(&Turn_PID);
				Run_Flag = 1;
			}
			else
			{
				Run_Flag = 0;
			}
		}
		if(Key_Num == 2)
		{
			Count--;
		}
		if(Key_Num == 3)
		{
			Count += 10;
		}
		if(Key_Num == 4)
		{
			Count -= 10;
		}

		OLED_Clear();
		OLED_Printf(0,0,OLED_6X8,"  angel");
		OLED_Printf(0,8,OLED_6X8,"P:%05.2f",Angel_PID.Kp);
		OLED_Printf(0,16,OLED_6X8,"I:%05.2f",Angel_PID.Ki);
		OLED_Printf(0,24,OLED_6X8,"D:%05.2f",Angel_PID.Kd);
		OLED_Printf(0,32,OLED_6X8,"T:%05.2f",Angel_PID.Target);
		OLED_Printf(0,40,OLED_6X8,"A:%05.2f",Angel_Gy_F);
		OLED_Printf(0,48,OLED_6X8,"O:%05.2f",Angel_PID.Out);
		
		OLED_Printf(50,0,OLED_6X8,"Speed");
		OLED_Printf(50,8,OLED_6X8,"P:%05.2f",Speed_PID.Kp);
		OLED_Printf(50,16,OLED_6X8,"I:%05.2f",Speed_PID.Ki);
		OLED_Printf(50,24,OLED_6X8,"D:%05.2f",Speed_PID.Kd);
		OLED_Printf(50,32,OLED_6X8,"T:%05.2f",Speed_PID.Target);
		OLED_Printf(50,40,OLED_6X8,"A:%05.2f",Avg_Speed);
		OLED_Printf(50,48,OLED_6X8,"O:%05.2f",Speed_PID.Out);
		OLED_Printf(56,48,OLED_6X8,"O:%05.2f",Angel_PID.Offset);
		OLED_Printf(88,0,OLED_6X8,"Turn");
		OLED_Printf(88,8,OLED_6X8,"P:%05.2f",Turn_PID.Kp);
		OLED_Printf(88,16,OLED_6X8,"I:%05.2f",Turn_PID.Ki);
		OLED_Printf(88,24,OLED_6X8,"D:%05.2f",Turn_PID.Kd);
		OLED_Printf(88,32,OLED_6X8,"T:%05.2f",Turn_PID.Target);
		OLED_Printf(88,40,OLED_6X8,"A:%05.2f",Dif_Speed);
		
		BlueSerial_Printf("[plot,%f,%f,%f]",Angel_PID.errorInt,Speed_PID.errorInt,Turn_PID.errorInt);
//		if(BlueSerial_RxFlag == 1)
//		{
//			OLED_Printf(0,48,OLED_8X16,"%s",BlueSerial_RxPacket);
//			OLED_Update();
//			BlueSerial_RxFlag = 0;
//		}
		OLED_Update();
			if (BlueSerial_RxFlag == 1)
		{
			
			//strtok strcmp atoi/atof
			
			char *Tag = strtok(BlueSerial_RxPacket, ",");
			if (strcmp(Tag, "key") == 0)
			{
				char *Name = strtok(NULL, ",");
				char *Action = strtok(NULL, ",");
				
			}
			else if (strcmp(Tag, "slider") == 0)
			{
				char *Name = strtok(NULL, ",");
				char *Value = strtok(NULL, ",");
				if(strcmp(Name,"KP") == 0)
				{
					Angel_PID.Kp = atof(Value);
				}
				else if(strcmp(Name,"KI") == 0)
				{
					Angel_PID.Ki = atof(Value);
				}
				else if(strcmp(Name,"KD") == 0)
				{
					Angel_PID.Kd = atof(Value);
				}
				else if(strcmp(Name,"SKP") == 0)
				{
					Speed_PID.Kp = atof(Value);
				}
				else if(strcmp(Name,"SKI") == 0)
				{
					Speed_PID.Ki = atof(Value);
				}
				else if(strcmp(Name,"SKD") == 0)
				{
					Speed_PID.Kd = atof(Value);
				}
				else if(strcmp(Name,"TKP") == 0)
				{
					Turn_PID.Kp = atof(Value);
				}
				else if(strcmp(Name,"TKI") == 0)
				{
					Turn_PID.Ki = atof(Value);
				}
				else if(strcmp(Name,"TKD") == 0)
				{
					Turn_PID.Kd = atof(Value);
				}
				else if(strcmp(Name,"Off") == 0)
				{
					Angel_PID.Offset = atof(Value);
				}
			}
			else if (strcmp(Tag, "joystick") == 0)
			{
				int8_t LH = atoi(strtok(NULL, ","));
				int8_t LV = atoi(strtok(NULL, ","));
				int8_t RH = atoi(strtok(NULL, ","));
				int8_t RV = atoi(strtok(NULL, ","));
				
				Speed_PID.Target = LV / 25.0;
				Turn_PID.Target = RH / 25.0;
			}
			
			BlueSerial_RxFlag = 0;
		}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	static uint8_t count,count1;
	if(htim->Instance == TIM1)
	{
			Key_Tick();
			count++;
			if(count >= 10)
			{
				count = 0;
				float a = 0.01;
				MPU6050_Getdata(&AX,&AY,&AZ,&GX,&GY,&GZ);
				AngelAcc = -atan2(AX,AZ) / 3.14159 * 180;
				GY += 68.3;
				AngelAcc += 1.8;
				AngelGyroY = Angel_Gy_F + GY / 32768.0 * 2000 * 0.01;
				Angel_Gy_F = a*AngelAcc + (1 - a)* AngelGyroY;
				
				if(Angel_Gy_F >= 50 || Angel_Gy_F <= -50)
				{
					Run_Flag = 0;
				}
				if(Run_Flag)
				{
					Angel_PID.Actual = Angel_Gy_F;
					
					PID_Update(&Angel_PID);
					
					Avg_PWM = -Angel_PID.Out;
					
					PWM_L = Avg_PWM + Dif_PWM / 2;
					PWM_R = Avg_PWM - Dif_PWM / 2;
					
					if(PWM_L > 100){PWM_L = 100;}else if(PWM_L < -100){PWM_L = -100;}
					if(PWM_R > 100){PWM_R = 100;}else if(PWM_R < -100){PWM_R = -100;}
					Set_PWM(1,PWM_L);
					Set_PWM(2,PWM_R);
			}
				else
				{
					Set_PWM(1,0);
					Set_PWM(2,0);
				}
			}
			count1++;
			if(count1 >= 50)
			{
				count1 = 0;
				Speed_L = Encoder_GetL() / 44.0 / 0.05 / 9.27666;
				Speed_R = Encoder_GetR() / 44.0 / 0.05 / 9.27666;
				Avg_Speed = (Speed_L+Speed_R) / 2.0;
				Dif_Speed = (Speed_L - Speed_R);
				if(Run_Flag)
				{
					Speed_PID.Actual = Avg_Speed;
					//Speed_PID.Target = 0;
					PID_Update(&Speed_PID);
					Angel_PID.Target = Speed_PID.Out;
				}
				Turn_PID.Actual = Dif_Speed;
				PID_Update(&Turn_PID);
				Dif_PWM = Turn_PID.Out;
			}
	}
}

int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&huart1,(uint8_t*)&ch,1,HAL_MAX_DELAY);			//将printf的底层重定向到自己的发送字节函数
	return ch;
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
