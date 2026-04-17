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
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include "stdio.h"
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
char str1[100];
char str2[100];
int count = 1;
int cou = 1;
int mod = 0;
char receiveData[100];
int nx = -1;
int ny = -1;
int nx1;
int ny1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//超声波测距
int upEdge = 0;
int downEdge = 0;
float distance = 0;
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if (htim == &htim1 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)
	{
		upEdge = HAL_TIM_ReadCapturedValue(&htim1,TIM_CHANNEL_3);
		downEdge = HAL_TIM_ReadCapturedValue(&htim1,TIM_CHANNEL_4);
		distance = (downEdge - upEdge)*0.034/2;
	}
}



//舵机旋转
int duty = 0;
int counter0 = 0;
int counter = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim == &htim2)
	{
		counter0++;
		if (counter0 >= 40)
		{
			counter0 = 0;
		}
		if (counter0 >=20)
		{
			counter = 40 - counter0;
		}
		if (counter0 < 20)
		{
			counter = counter0;
		}
		 duty = (2.5 + 0.5 * counter) / 100.0 * 2000; 
     __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, (uint32_t)duty); 
		if (counter == 20)
		{
			OLED_ClearRAM();
			OLED_RefreshRAM();
		}
	}
}



//按键
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
//KEY1
	if(GPIO_Pin == KEY1_Pin)
	{
			count = 0 - count;
			OLED_ClearRAM();
			OLED_RefreshRAM();
	}
	
	
//KEY2
	if(GPIO_Pin == KEY2_Pin)
	{
			cou = 0 - cou;	
			OLED_ClearRAM();
			OLED_RefreshRAM();
	}
}


//连线函数
void OLED_DrawLine(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1) {
    int x, y;
    int dx, dy;
    int sx, sy;
    int err;
    int e2;

    dx = abs(x1 - x0);
    dy = abs(y1 - y0);

    if (x0 < x1) 
		{
			sx = 1;
			for(int i = x0; i <= x1; i++)
			{
				for(int n = 0; n < 63; n++)
				{
					OLED_SetPixel(i, n, 0);
				}
			}
		}
    else 
		{
			sx = -1;
			for(int i = x0; i <= x1; i--)
			{
				for(int n = 0; n < 63; n++)
				{
					OLED_SetPixel(i, n, 0);
				}
			}
		}

    if (y0 < y1) sy = 1;
    else sy = -1;

    err = ((dx > dy) ? dx : -dy) / 2;

    x = x0;
    y = y0;

    for (;;) {
        OLED_SetPixel(x, y, 1); // 1 表示点亮该点

        if (x == x1 && y == y1) break;

        e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x += sx;
        }
        if (e2 < dy) {
            err += dx;
            y += sy;
        }
    }
}



//蓝牙中断
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart == &huart3)
	{
			if(strcmp(receiveData,"start")==0)
			{
				mod = 1;
				HAL_UART_Transmit_DMA(&huart3, (uint8_t*)receiveData, sizeof(receiveData));
			}
			
			HAL_UARTEx_ReceiveToIdle_DMA(&huart3, (uint8_t*)receiveData, sizeof(receiveData));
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
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM4_Init();
  MX_TIM2_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
	OLED_Init(); 
	HAL_Delay(20);
	
	
	
	
	//开机动画
	OLED_FullyClear();
	OLED_ShowStr(12,12,(uint8_t*)"2024020905018",2);
	OLED_ShowMixedCH(40,36,(uint8_t*)"赖鹏旭");
	OLED_RefreshRAM();
	HAL_Delay(1000);

	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image1);
	OLED_RefreshRAM();
	HAL_Delay(500);

	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image1);
	OLED_RefreshRAM();
	HAL_Delay(500);


	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image2);
	OLED_RefreshRAM();
	HAL_Delay(500);

	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image2);
	OLED_RefreshRAM();
	HAL_Delay(500);


	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image3);
	OLED_RefreshRAM();
	HAL_Delay(500);

	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
	OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image3);
	OLED_RefreshRAM();
	HAL_Delay(500);

	OLED_FullyClear();
	OLED_RefreshRAM();

	HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
	
	
	
	
	HAL_UARTEx_ReceiveToIdle_DMA(&huart3, (uint8_t*)receiveData, sizeof(receiveData));
	
	HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_3);
	HAL_TIM_Base_Start_IT(&htim2);
	
	HAL_TIM_Base_Start(&htim1);
	HAL_TIM_IC_Start(&htim1,TIM_CHANNEL_3);
	HAL_TIM_IC_Start_IT(&htim1,TIM_CHANNEL_4);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//扫描模式
		if(count > 0)
		{
				//超声波测距
				HAL_GPIO_WritePin(Trig_GPIO_Port,Trig_Pin,GPIO_PIN_SET);
				HAL_Delay(1);
				HAL_GPIO_WritePin(Trig_GPIO_Port,Trig_Pin,GPIO_PIN_RESET);
				__HAL_TIM_SET_COUNTER(&htim1,0);
				HAL_Delay(100);
				
				
				
				if(distance>80)
				{
					sprintf(str1, "");
				}
				else
				{
					sprintf(str1, "%f",distance);
				}
				
				
				if(distance < 1)
				{
					sprintf(str1, " ");
				}
			
			
				//蓝牙传输
				if(mod == 1)
				{
					HAL_UART_Transmit_DMA(&huart3, (uint8_t*)str1, sizeof(distance));
				}
			
				//OLED显示
			  if(cou > 0)
				{
					OLED_ClearRAM();
					OLED_ShowMixedCH(0, 0, (uint8_t*) "扫描模式");
					OLED_ShowStr(24,24,(uint8_t*)str1,2);
					OLED_RefreshRAM();
				}
				
				//显示图像
				if(cou < 0)
				{
					if(distance > 80)
					{

					}
					if(distance <= 80 && distance >1)
					{



							nx1 = (int)6.4 * counter - 1;
							ny1 = 63 -(int)distance * 0.8;
							OLED_DrawLine(nx, ny, nx1, ny1);
							OLED_RefreshRAM();
							if(counter >= 15)
							{
								OLED_ClearRAM();
							}
							nx = nx1;
							ny = ny1;		
						OLED_SetPixel(nx, ny, 1);
					}
					HAL_Delay(500);
				}
				
				
				
				
				//蜂鸣器报警
				if(distance <= 20.0 && distance > 1)
				{
					HAL_GPIO_WritePin(Buzzer_GPIO_Port,Buzzer_Pin,GPIO_PIN_RESET);
				}
				else
				{
					HAL_GPIO_WritePin(Buzzer_GPIO_Port,Buzzer_Pin,GPIO_PIN_SET);
				}
		}
	


//跟踪模式		
		if(count < 0)
		{
			OLED_ClearRAM();
			OLED_ShowMixedCH(0, 0, (uint8_t*) "跟踪模式");
			sprintf(str2, "%d",counter*9);
			OLED_ShowStr(52,24,(uint8_t*)str2,2);
			OLED_RefreshRAM();
			if(distance <= 80)
			{
				HAL_TIM_Base_Stop_IT(&htim2);
			}
			if(distance > 80)
			{
				HAL_TIM_Base_Start_IT(&htim2);
			}
			HAL_Delay(20);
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
