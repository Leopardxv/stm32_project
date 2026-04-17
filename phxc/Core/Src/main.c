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
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_mpu6050.h"
#include "stdio.h"
#include "oled.h"
#include "pid.h"
#include "font.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint32_t ZA_COUNT=0;
uint32_t ZB_COUNT=0;
int ZZF;
uint32_t MEM_ZA_COUNT;
uint32_t MEM_ZB_COUNT;
float ZA_V;
float ZB_V;
uint32_t YA_COUNT=0;
uint32_t YB_COUNT=0;
int YZF;
uint32_t MEM_YA_COUNT;
uint32_t MEM_YB_COUNT;
float YA_V;
float YB_V;
short x,y,z;
int judge;
extern float pitch,roll,yaw;
extern int MOTO1,MOTO2;
extern short a,b,c;
int cnt=0;
int flag=0;
int mark=1;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
   if(GPIO_Pin==ZA_Pin)
   {
   ZA_COUNT++;
   ZZF=HAL_GPIO_ReadPin(ZB_GPIO_Port,GPIO_Pin);
   }
   
   
   if(GPIO_Pin==ZB_Pin)
   {
   ZB_COUNT++;
   }
   
   if(GPIO_Pin==YA_Pin)
   {
   YA_COUNT++;
   ZZF=HAL_GPIO_ReadPin(YB_GPIO_Port,GPIO_Pin);
   }
   
   
   if(GPIO_Pin==YB_Pin)
   {
   YB_COUNT++;
   }
}
//计算实时速度�?

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM3)//0.1s
  {
   MEM_ZA_COUNT=ZA_COUNT;
	  ZA_COUNT=0;
   MEM_ZB_COUNT=ZB_COUNT;
	  ZB_COUNT=0;
   ZA_V=MEM_ZA_COUNT*0.006847;
   ZB_V=MEM_ZB_COUNT*0.006847;
	  
   MEM_YA_COUNT=YA_COUNT;
	  YA_COUNT=0;
   MEM_YB_COUNT=YB_COUNT;
	  YB_COUNT=0;
   YA_V=MEM_YA_COUNT*0.006847;
   YB_V=MEM_YB_COUNT*0.006847;
  }
  //计算速度�?
  
  
  if(htim->Instance == TIM9)//0.01s
  {
		
//	   Control();
//	   MPU_Get_Euler_Angles(&pitch,&roll,&yaw);
//	   MPU_Get_Gyroscope(&x,&y,&z);
//	  MPU_Get_Euler_Angles(&pitch,&roll,&yaw);
//	  flag=1;
	  Control();
	  	  
  }

}

int Absolute(int p)
{
if(p>0)
	return p;
else
	return -p;
}

void moto_load(int moto1,int moto2)
{
HAL_GPIO_WritePin(STBY_GPIO_Port,STBY_Pin,GPIO_PIN_SET);
if(moto1>0)
{
 HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_SET);
 HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_RESET);
}
else
{
 HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_RESET);
 HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_SET);
}
//__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_2,Absolute(moto1));
TIM2->CCR2 = Absolute(moto1);
if(moto2>0)
{
 HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_RESET);
 HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_SET);
}
else
{
 HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_SET);
 HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_RESET);
}
//__HAL_TIM_SetCompare(&htim4,TIM_CHANNEL_2,Absolute(moto2));
TIM4->CCR2 = Absolute(moto2);
}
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
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  MPU_Init();
  MPU_Calibrate_Gyro();
  MX_TIM9_Init();
 HAL_TIM_Base_Start_IT(&htim3);

 HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
 HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_2);
  OLED_DisPlay_On();
  OLED_Init();

  OLED_NewFrame();
  OLED_DrawImage(0,0,&N5Img,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  OLED_NewFrame();
  OLED_DrawImage(0,0,&N4Img,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  OLED_NewFrame();
  OLED_DrawImage(0,0,&N3Img,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  OLED_NewFrame();
  OLED_DrawImage(0,0,&N2Img,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  OLED_NewFrame();
  OLED_DrawImage(0,0,&N1Img,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  OLED_NewFrame();
  OLED_DrawImage(0,0,&NImg,OLED_COLOR_NORMAL);
  OLED_ShowFrame();
  HAL_Delay(200);
  HAL_TIM_Base_Start_IT(&htim9);
//  OLED_DisPlay_Off();

//  moto_load(7000,7000);//满转8400


//  moto_load(200,200);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    
// HAL_Delay(100);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

//	  MPU_Get_Gyroscope(&x,&y,&z);
//	  MPU_Get_Accelerometer(&x,&y,&z);
//	  if(flag==1)
//	  {

////	  MPU_Get_Euler_Angles(&pitch,&roll,&yaw);
//	  flag=0;
////		  mark++;
////		  cnt++;
//	  }
//	  MPU_Get_Gyroscope(&x,&y,&z);

	  OLED_NewFrame();
////	  OLED_PrintString(0,0,"cnt",&font16x16,OLED_COLOR_NORMAL);
////	  char cnt_char[20];
////	  sprintf(cnt_char,"%d",cnt);
////	  OLED_PrintString(50,0,cnt_char,&font16x16,OLED_COLOR_NORMAL);
//	  
	  OLED_PrintString(0,15,"roll",&font16x16,OLED_COLOR_NORMAL);
	  char roll_char[20];
	  sprintf(roll_char,"%.4f",roll);
	  OLED_PrintString(50,15,roll_char,&font16x16,OLED_COLOR_NORMAL);
//	  
////	  OLED_PrintString(0,30,"yaw",&font16x16,OLED_COLOR_NORMAL);
////	  char yaw_char[20];
////	  sprintf(yaw_char,"%.4f",yaw);
////	  OLED_PrintString(50,30,yaw_char,&font16x16,OLED_COLOR_NORMAL);
//	  
//	  OLED_PrintString(0,30,"MOTO1",&font16x16,OLED_COLOR_NORMAL);
//	  char MOTO1_char[20];
//	  sprintf(MOTO1_char,"%d",MOTO1);
//	  OLED_PrintString(60,30,MOTO1_char,&font16x16,OLED_COLOR_NORMAL);
//	  
//	  OLED_PrintString(0,45,"MOTO2",&font16x16,OLED_COLOR_NORMAL);
//	  char MOTO2_char[20];
//	  sprintf(MOTO2_char,"%d",MOTO2);
//	  OLED_PrintString(60,45,MOTO2_char,&font16x16,OLED_COLOR_NORMAL);
//	  
////	  char x_char[20];
////	  sprintf(x_char,"%d",x);
////	  char y_char[20];
////	  sprintf(y_char,"%d",y);
////	  char z_char[20];
////	  sprintf(z_char,"%d",z);
////	  OLED_PrintString(0,47,x_char,&font16x16,OLED_COLOR_NORMAL);
////	  OLED_PrintString(40,47,y_char,&font16x16,OLED_COLOR_NORMAL);
////	  OLED_PrintString(80,47,z_char,&font16x16,OLED_COLOR_NORMAL);
	  OLED_ShowFrame();
//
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
