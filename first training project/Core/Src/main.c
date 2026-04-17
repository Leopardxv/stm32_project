/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "headfile.h"	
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
int mode = 1;
int period = 2;
int count = 1;
int cou = 2;
uint16_t value[2];
float voltage = 0.0;
float volt = 0.0;
float Vref;
float Vf = 1.5;
uint8_t tem, tem_f, hum;
int tem_set=25;
char str1[50];
char str2[50];
char str3[50];
char str4[50];
char str5[50];
char str6[50];
char str7[50];
char receivedData[100];
int co_count = 0;
int color[7][3]= {{1,0,0},
									{0,1,0},
									{0,0,1},
									{1,1,0},
									{1,0,1},
									{0,1,1},
									{1,1,1}};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == KEY0_Pin)
	{
		HAL_Delay(100);
		if(HAL_GPIO_ReadPin(KEY0_GPIO_Port, KEY0_Pin) == 1)
		{
			if(mode == 9)
			{
				mode = 1;
			}
			else
			{
				mode += 1;
			}
		}
	}
	if(GPIO_Pin == KEY3_Pin)
	{
		HAL_Delay(500);
		if(HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == 1)
		{
			switch (mode)
			{
				case 3:
					HAL_GPIO_TogglePin(LED0_GPIO_Port,LED0_Pin);
					break;
				case 4:
					if(period == 3)
					{
						period = 1;
					}
					else
					{
						period += 1;
					}
					count = period * 2;
					break;
				case 5:
					if(cou == 3)
					{
						cou = 1;
					}
					else
					{
						cou++;
					}
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, cou * 25);
					break;
				case 6:
					if(Vf == 2.5)
					{
						Vf = 0.5;
					}
					else
					{
						Vf += 1;
					}
					break;
				case 9:
					if(co_count == 6)
					{
						co_count = 0;
					}
					else
					{
						co_count += 1;
					}
					break;
			}
		}
	}
}


void led_color_show(int x[])
{
	if (x[0] == 1)
	{
		HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
	}
	if (x[0] == 0)
	{
		HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
	}
	if (x[1] == 1)
	{
		HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_SET);
	}
	if (x[1] == 0)
	{
		HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
	}
	if (x[2] == 1)
	{
		HAL_GPIO_WritePin(LED_BLUE_GPIO_Port,LED_BLUE_Pin,GPIO_PIN_SET);
	}
	if (x[2] == 0)
	{
		HAL_GPIO_WritePin(LED_BLUE_GPIO_Port,LED_BLUE_Pin,GPIO_PIN_RESET);
	}
}	
									
									
									






void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == (&htim3))
    {
			if (count == 6)
			{
				count = 1;
			}
			else
			{
				count++;
			}
			
			
			if (count == 2||count == 4||count == 6)
			{
				HAL_GPIO_TogglePin(LED0_GPIO_Port,LED0_Pin);
			}
			
			
			switch (period)
			{
				case 1:
						HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin);
					break;
				case 2:
					if (count == 2||count == 4||count == 6)
					{
						HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin);
					}
					break;
				case 3:
					if (count == 3||count == 6)
					{
						HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin);
					}
					break;
			}
			
    }
}



void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(receivedData[3] == '0')
	{
		if(mode == 9)
			{
				mode = 1;
			}
			else
			{
				mode += 1;
			}
	}
	if(strcmp(receivedData,"key2")==0)
	{
		switch (mode)
			{
				case 3:
					HAL_GPIO_TogglePin(LED0_GPIO_Port,LED0_Pin);
					break;
				case 4:
					if(period == 3)
					{
						period = 1;
					}
					else
					{
						period += 1;
					}
					count = period * 2;
					break;
				case 5:
					if(cou == 3)
					{
						cou = 1;
					}
					else
					{
						cou++;
					}
					__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, cou * 25);
					break;
				case 9:
					if(co_count == 6)
					{
						co_count = 0;
					}
					else
					{
						co_count += 1;
					}
					break;
			}
	}
		HAL_Delay(100);
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t *)receivedData,sizeof(receivedData));
}




void Mode_1()
{
	if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin) == 1)
	{
		HAL_Delay(50);
		if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin) == 1)
		{
			HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
		}
	}
	else
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	}
	OLED_FullyClear();
	OLED_ShowStr(0, 40,(uint8_t*)"MODE 1", 2);
	OLED_RefreshRAM();
}


void Mode_2()
{
	if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin) == 1)
	{
		HAL_Delay(50);
		if(HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin) == 1)
		{
			HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
		}
	}
	else
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
	}
	OLED_FullyClear();
	OLED_ShowStr(0, 40,(uint8_t*)"MODE 2", 2);
	OLED_RefreshRAM();
}


void Mode_3()
{
	OLED_FullyClear();
	OLED_ShowStr(0, 40,(uint8_t*)"MODE 3", 2);
	OLED_RefreshRAM();
}


void Mode_4()
{
	HAL_TIM_Base_Start_IT(&htim3);
	OLED_FullyClear();
	sprintf(str5, "%d",period);
	OLED_ShowStr(40, 20,(uint8_t*)str5, 2);
	OLED_ShowStr(80, 20,(uint8_t*)"s", 2);
	OLED_ShowStr(0, 40,(uint8_t*)"MODE 4", 2);
	OLED_RefreshRAM();
}


void Mode_5()
{
	HAL_TIM_Base_Stop_IT(&htim3);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);   
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2); 
	for(int i = 0; i < 100; i++)
	{
		if(mode == 5)
		{
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, i);
			HAL_Delay(10);
		}
		else
			break;
	}
	for(int i = 99; i >= 0; i--)
	{
		if(mode == 5)
		{
			__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, i);
			HAL_Delay(10);
		}
		else
			break;
	}
	OLED_FullyClear();
	OLED_ShowStr(60, 20,(uint8_t*)"PWM", 2);
	OLED_ShowStr(0, 40,(uint8_t*)"MODE 5", 2);
	OLED_RefreshRAM();
}

void Mode_6()
{
	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);	
	OLED_FullyClear();
	HAL_ADC_Start_DMA(&hadc1,(uint32_t*)value,sizeof(value)/sizeof(uint16_t));
	Vref=1.2*(4095.0/(float)value[0]);
	voltage =(value[0]/ 4095.0)*Vref;
	sprintf(str6, "> %f",Vf);
	sprintf(str7, "< %f",Vf);
	if (voltage > Vf)
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
		OLED_ShowStr(60, 20,(uint8_t*)str6, 2);
		HAL_UART_Transmit_DMA(&huart1,(uint8_t*)str6,sizeof(str6));
	  HAL_Delay(100);
	}
	else
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
		OLED_ShowStr(60, 20,(uint8_t*)str7, 2);
		HAL_UART_Transmit_DMA(&huart1,(uint8_t*)str7,sizeof(str7));
		HAL_Delay(100);
	}
		OLED_ShowStr(0, 40,(uint8_t*)"MODE 6", 2);
		OLED_RefreshRAM();
}

void Mode_7()
{
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);   
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2); 
	OLED_FullyClear();
	HAL_ADC_Start_DMA(&hadc1,(uint32_t*)value,sizeof(value)/sizeof(uint16_t));
	Vref=1.2*(4095.0/(float)value[1]);
	volt =(value[1]/ 4095.0)*Vref;
	if (volt > 2)
	{
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 99);
		OLED_ShowStr(60, 20,(uint8_t*)"high", 2);
	}
	if (volt < 1.3)
	{
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 39);
		OLED_ShowStr(60, 20,(uint8_t*)"low", 2);
	}
	if (volt <= 2 && volt >= 1.3)
	{
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 69);
		OLED_ShowStr(60, 20,(uint8_t*)"middle", 2);
	}
		OLED_ShowStr(0, 40,(uint8_t*)"MODE 7", 2);
		OLED_RefreshRAM();
}


void Mode_8()
{
	HAL_ADC_Stop(&hadc1);
	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_2);	
	dht11_check();
	dht11_read_data(&tem,&tem_f,&hum);
		OLED_FullyClear();
		OLED_ShowCN(0,0,(uint8_t*)"ÎÂ");
		OLED_ShowCN(20,0,(uint8_t*)"¶È");
		OLED_ShowStr(40, 0,(uint8_t*)":", 2);
		sprintf(str1, "%d",tem);
		sprintf(str2, "%d",tem_f);
		sprintf(str3, "%d",hum);
		OLED_ShowStr(60, 0,(uint8_t*)str1, 2);
		OLED_ShowStr(80, 0,(uint8_t*)".", 2);
		OLED_ShowStr(90, 0,(uint8_t*)str2, 2);
		OLED_ShowCN(110,0,(uint8_t*)"¡æ");
		OLED_ShowCN(0,20,(uint8_t*)"Êª");
		OLED_ShowCN(20,20,(uint8_t*)"¶È");
		OLED_ShowStr(40, 20,(uint8_t*)":", 2);
		OLED_ShowStr(60, 20,(uint8_t*)str3, 2);
		OLED_ShowStr(80, 20,(uint8_t*)"%", 2);
		OLED_ShowStr(0, 40,(uint8_t*)"MODE 8", 2);
		OLED_RefreshRAM();
	
	if(tem>=tem_set)
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
	}
	
	sprintf(str4, "tem:%d¡æ; hum:%d%%",tem,hum);
	HAL_UART_Transmit_DMA(&huart1,(uint8_t*)str4,sizeof(str4));
	HAL_Delay(100);
}


void Mode_9()
{
	led_color_show(color[co_count]);
		OLED_FullyClear();
		OLED_ShowStr(60, 20,(uint8_t*)str3, 2);
		switch(co_count)
		{
			case 0:
				OLED_ShowStr(60, 20,(uint8_t*)"red", 2);
				break;
			case 1:
				OLED_ShowStr(60, 20,(uint8_t*)"green", 2);
				break;
			case 2:
				OLED_ShowStr(60, 20,(uint8_t*)"blue", 2);
				break;
			case 3:
				OLED_ShowStr(60, 20,(uint8_t*)"yellow", 2);
				break;
			case 4:
				OLED_ShowStr(60, 20,(uint8_t*)"purple", 2);
				break;
			case 5:
				OLED_ShowStr(60, 20,(uint8_t*)"skyblue", 2);
				break;
			case 6:
				OLED_ShowStr(60, 20,(uint8_t*)"white", 2);
				break;
		}
		OLED_ShowStr(0, 40,(uint8_t*)"MODE 9", 2);
		OLED_RefreshRAM();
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
  MX_DMA_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_TIM5_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Stop_IT(&htim3);
	delay_init(84);
	HAL_Delay(20);
	OLED_Init();
	dht11_init();
	HAL_Delay(100);

	OLED_FullyClear();
	OLED_ShowStr(24,24,(uint8_t*)"Hello, LPX",2);
	OLED_RefreshRAM();
	HAL_Delay(1500);
	OLED_FullyClear();
	OLED_RefreshRAM();
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t *)receivedData,sizeof(receivedData));
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//		if (mode == 1)
//		{
//			Mode_1();
//		}
//		if (mode == 2)
//		{
//			Mode_2();
//		}
//		if (mode == 3)
//		{
//			Mode_3();
//		}
		
		HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET);
		switch(mode)
		{
			case 1:
				Mode_1();
				break;
			case 2:
				Mode_2();
				break;
			case 3:
				Mode_3();
				break;
			case 4:
				Mode_4();
				break;
			case 5:
				Mode_5();
				break;
			case 6:
					Mode_6();
					break;
			case 7:
					Mode_7();
					break;
			case 8:
					Mode_8();
					break;
			case 9:
					Mode_9();
					break;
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
