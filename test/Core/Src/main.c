/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "i2c.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
int num = 0;
int n0;
int f0 = 1;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == KEY1_Pin)
	{
		HAL_Delay(50);
		if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin)==GPIO_PIN_RESET)
		{
			if(f0 == 20)
			{
				f0 = 1;
			}
			else
			{
				f0++;
			}
		}
	}
}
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
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
	HAL_GPIO_WritePin(K1_GPIO_Port,K1_Pin,GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		if(f0 == 1)
		{
			num = 10;
		}
		if(f0 == 2)
		{
			num = 21;
		}
		if(f0 == 3)
		{
			num = 32;
		}
		if(f0 == 4)
		{
			num = 42;
		}
		if(f0 == 5)
		{
			num = 52;
		}
		if(f0 == 6)
		{
			num = 62;
		}
		if(f0 == 7)
		{
			num = 73;
		}
		if(f0 == 8)
		{
			num = 83;
		}
		if(f0 == 9)
		{
			num = 94;
		}
		if(f0 == 10)
		{
			num = 104;
		}
		if(f0 == 11)
		{
			num = 115;
		}
		if(f0 == 12)
		{
			num = 125;
		}		
		if(f0 == 13)
		{
			num = 136;
		}
		if(f0 == 14)
		{
			num = 146;
		}
		if(f0 == 15)
		{
			num = 156;
		}
		if(f0 == 16)
		{
			num = 167;
		}
		if(f0 == 17)
		{
			num = 177;
		}
		if(f0 == 18)
		{
			num = 188;
		}
		if(f0 == 19)
		{
			num = 198;
		}
		if(f0 == 20)
		{
			num = 209;
		}
		
		
		n0 = num;
		
		
		if (n0 >= 128)
		{
			HAL_GPIO_WritePin(ST1_GPIO_Port,ST1_Pin,GPIO_PIN_SET);
			n0 = n0 - 128;
		}
		else 
		{
			HAL_GPIO_WritePin(ST1_GPIO_Port,ST1_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 64)
		{
			HAL_GPIO_WritePin(ST2_GPIO_Port,ST2_Pin,GPIO_PIN_SET);
			n0 = n0 - 64;
		}
		else 
		{
			HAL_GPIO_WritePin(ST2_GPIO_Port,ST2_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 32)
		{
			HAL_GPIO_WritePin(ST3_GPIO_Port,ST3_Pin,GPIO_PIN_SET);
			n0 = n0 - 32;
		}
		else 
		{
			HAL_GPIO_WritePin(ST3_GPIO_Port,ST3_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 16)
		{
			HAL_GPIO_WritePin(ST4_GPIO_Port,ST4_Pin,GPIO_PIN_SET);
			n0 = n0 - 16;
		}
		else 
		{
			HAL_GPIO_WritePin(ST4_GPIO_Port,ST4_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 8)
		{
			HAL_GPIO_WritePin(ST5_GPIO_Port,ST5_Pin,GPIO_PIN_SET);
			n0 = n0 - 8;
		}
		else 
		{
			HAL_GPIO_WritePin(ST5_GPIO_Port,ST5_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 4)
		{
			HAL_GPIO_WritePin(ST6_GPIO_Port,ST6_Pin,GPIO_PIN_SET);
			n0 = n0 - 4;
		}
		else 
		{
			HAL_GPIO_WritePin(ST6_GPIO_Port,ST6_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 2)
		{
			HAL_GPIO_WritePin(ST7_GPIO_Port,ST7_Pin,GPIO_PIN_SET);
			n0 = n0 - 2;
		}
		else 
		{
			HAL_GPIO_WritePin(ST7_GPIO_Port,ST7_Pin,GPIO_PIN_RESET);
		}
		
		
		if (n0 >= 1)
		{
			HAL_GPIO_WritePin(ST8_GPIO_Port,ST8_Pin,GPIO_PIN_SET);
		}
		else 
		{
			HAL_GPIO_WritePin(ST8_GPIO_Port,ST8_Pin,GPIO_PIN_RESET);
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
