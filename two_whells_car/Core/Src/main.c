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
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "headfile.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t Fore,Back,Left,Right;
uint8_t ReceivedData[500];
uint32_t sys_tick;
JOYSTICK_TypeDef my_joystick;
extern int Encoder_Left, Encoder_Right;
extern float pitch, roll, yaw;
extern short gyrox,gyroy,gyroz;
extern short	aacx,aacy,aacz;
extern float distance;
extern uint8_t stop;
uint16_t value = 0;
float voltage = 0.0;
uint8_t display_distance[20];
uint8_t display_buf[20];
extern float Vertical_Kp, Vertical_Kd;			//ֱ���� ��������Kp��0~1000��Kd��0~10��
extern float Velocity_Kp,Velocity_Ki;		//�ٶȻ� ��������Kp��0~1��(Ki~=Kp/200)
extern float Turn_Kp,Turn_Kd;										//ת��
extern uint8_t ir_x1,ir_x2,ir_x3,ir_x4,ir_x5,ir_x6,ir_x7,ir_x8;
extern int Target_turn, Target_Speed;
extern float Turn_Kd;
uint32_t counter = 0;
int echo = 0;
extern int Encoder_S;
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
// void Read(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart == &huart1)
	{
		decode_pid((const char*)ReceivedData, &Vertical_Kp, &Vertical_Kd, &Velocity_Kp, &Turn_Kp, &Turn_Kd);
		Velocity_Ki = Velocity_Kp / 200.0;
//		HAL_UART_Transmit_DMA(&huart1, ReceivedData, Size);
	}
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, ReceivedData, sizeof(ReceivedData));
}






void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim == (&htim10))
	{
		counter++;
		
		
		
		if(echo)
		{
			if(counter < 50)
			{
				Target_Speed = 0;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
			else if(counter == 50)
			{
				Encoder_S = 0;
			}
			else if(counter < 100)
			{
				Target_Speed = -12;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
			else if(counter == 100)
			{
				Encoder_S = 0;
			}
			else if(counter < 160)
			{
				Target_Speed = 0;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
			else if(counter == 160)
			{
				Encoder_S = 0;
			}
			else if(counter < 185)
			{
				Target_Speed = 8;
				Target_turn = 25;
				Turn_Kd = 0;
			}
			else if(counter == 185)
			{
				Encoder_S = 0;
			}
			else if(counter < 250)
			{
				Target_Speed = 0;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
			else if(counter == 250)
			{
				Encoder_S = 0;
			}
			else if(counter < 285)
			{
				Target_Speed = 8;
				Target_turn = -45;
				Turn_Kd = 0;
			}
			else if(counter == 285)
			{
				Encoder_S = 0;
			}
			else if(counter < 350)
			{
				Target_Speed = 0;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
			else if(counter == 350)
			{
				Encoder_S = 0;
			}
			else if(counter < 370)
			{
				Target_Speed = 12;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}
//			else if(counter == 360)
//			{
//				Encoder_S = 0;
//			}
			else if(counter < 380)
			{
				Target_Speed = 8;
				Target_turn = 25;
				Turn_Kd = 0;
			}
			else if(counter == 380)
			{
				Encoder_S = 0;
			}
			else if(counter < 470)
			{
				Target_Speed = 0;
				Target_turn = 0;
				Turn_Kd = 0.8;
			}

			else
			{
				echo = 0;
			}
		}		
	}
}






//void Echo(void)
//{
//	if(echo)
//	{
//		if(counter <= 60)
//		{
//			Target_Speed = 0;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else if(counter <= 150)
//		{
//			Target_Speed = 3;
//			Target_turn = 25;
//			Turn_Kd = 0;
//		}
//		else if(counter <= 210)
//		{
//			Target_Speed = 0;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else if(counter <= 300)
//		{
//			Target_Speed = 12;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else if(counter <= 330)
//		{
//			Target_Speed = 0;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else if(counter <= 420)
//		{
//			Target_Speed = 3;
//			Target_turn = -25;
//			Turn_Kd = 0;
//		}
//		else if(counter <= 450)
//		{
//			Target_Speed = 0;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else if(counter <= 480)
//		{
//			Target_Speed = 12;
//			Target_turn = 0;
//			Turn_Kd = 0.8;
//		}
//		else
//		{
//			echo = 0;
//		}
//	}
//}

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
  MX_ADC1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_I2C3_Init();
  MX_USB_DEVICE_Init();
  MX_TIM9_Init();
  MX_I2C2_Init();
  MX_TIM10_Init();
  /* USER CODE BEGIN 2 */
	OLED_Init();
	OLED_ON();
	MPU_Init();
	mpu_dmp_init();
	HAL_Delay(50);
	HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, ReceivedData, sizeof(ReceivedData));
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
	HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
	HAL_TIM_Base_Start_IT(&htim10);
	Load(0,0);
	AX_PS2_Init();
	
	
//	//oled
//	OLED_ClearRAM();
//	OLED_ShowStr(1, 1, (uint8_t *)"hello!!!", 1);
//	OLED_RefreshRAM();
//	//led
//	HAL_GPIO_WritePin(LED_LEFT_GPIO_Port, LED_LEFT_Pin, GPIO_PIN_SET);
//	HAL_GPIO_WritePin(LED_RIGHT_GPIO_Port, LED_RIGHT_Pin, GPIO_PIN_SET);
//	//buzzer
//	HAL_GPIO_WritePin(GPIO_BUZZER_GPIO_Port, GPIO_BUZZER_Pin, GPIO_PIN_RESET);
//	//usart
//	if(HAL_GPIO_ReadPin(STATE_GPIO_Port, STATE_Pin) == 1)
//	{
//		HAL_UART_Transmit_DMA(&huart1, (uint8_t *)"hello!!!", sizeof("hello!!!"));
//	}

	
	
	
	
	
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//		//echo
//		GET_Distance();
//		sprintf((char*)display_distance, "distance:%.2f", distance);
//		OLED_ClearRAM();
//		OLED_ShowStr(1, 1, display_distance, 1);
//		OLED_RefreshRAM();	
//		//mpu6050
//		mpu_dmp_get_data(&pitch, &roll, &yaw);
//		//bluetooth
//		HAL_UART_Transmit_DMA(&huart1, display_buf, sizeof(display_buf));
//		HAL_Delay(50);	
//		//encoder
//		Read();
//		OLED_ClearRAM();
//		sprintf((char*)display_buf, "left:%d        ", Encoder_Left);
//		OLED_ShowStr(1, 1, display_buf, 1);
//		sprintf((char*)display_buf, "right:%d        ", Encoder_Right);
//		OLED_ShowStr(1, 21, display_buf, 1);
//		OLED_RefreshRAM();

//		HAL_ADC_Start(&hadc1);
//		if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
//		{
//			value = HAL_ADC_GetValue(&hadc1);
//			voltage = (value / 4095.0) * 3.3 * 6.0;
//		}
//		HAL_ADC_Stop(&hadc1);
		
		OLED_ClearRAM();
		sprintf((char*)display_buf, "Target_Speed:%d        ", Target_Speed);
		OLED_ShowStr(1, 1, display_buf, 1);
		sprintf((char*)display_buf, "Target_turn:%d      ", Target_turn);
		OLED_ShowStr(1, 13, display_buf, 1);
		sprintf((char*)display_buf, "Turn_Kd:%.2f        ", Turn_Kd);
		OLED_ShowStr(1, 25, display_buf, 1);
		sprintf((char*)display_buf, "distance:%.2f        ", distance);
		OLED_ShowStr(1, 37, display_buf, 1);
		sprintf((char*)display_buf, "voltage:%.2f       ", voltage);
		OLED_ShowStr(1, 49, display_buf, 1);
		OLED_RefreshRAM();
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
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
//void Read(void)
//{
//	if (uwTick - sys_tick < 10)
//	{
//		return;
//	}
//	
//	sys_tick = uwTick;
//	Encoder_Left = Read_Speed(&htim4);
//	Encoder_Right = -Read_Speed(&htim2);
//}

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
