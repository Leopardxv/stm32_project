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
#include "dht11.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "delay.h"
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
char str1[50];
char str2[50];
char str3[50];
char str4[50];
char str5[50];
char receivedData[100];
int tem_set=25;
int perd=2;
int delay;
int counter = 0;
uint8_t tem, tem_f, hum;
int16_t x;
int16_t y;
char str01[50];
char str02[50];
char str03[50];
int count;
int num;
int numb;
int trf;
int trf_f;
int Last_y = 0;
uint8_t OLED_GRAM[8][128];
uint8_t recv1;
uint8_t recv2;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

int Tem_f_transform(int tem_f)
{
	if(tem_f<=2)
	{
	trf=0;
	}
	if(tem_f>=8)
	{
	trf=3;
	}
	else
	{
		if(tem_f<=4)
		{
		trf=1;
		}
		if(tem_f>=5)
		{
		trf=2;
		}
	}
	return trf;
}









void OLED_DrawLine(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1) {
    int x, y;
    int dx, dy;
    int sx, sy;
    int err;
    int e2;

    dx = abs(x1 - x0);
    dy = abs(y1 - y0);

    if (x0 < x1) sx = 1;
    else sx = -1;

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









 
void shiftOledLeftBy16(void) {
    uint8_t i, j;
    for (i = 0; i < 64; i++) { 
        for (j = 16; j<128; j++) { 
            uint8_t pixel = OLED_GetPixel(j, i); 
            OLED_SetPixel(j - 16, i, pixel); 
            OLED_SetPixel(j, i, 0); 
        }
    }
}












void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim5)
	{
		
					shiftOledLeftBy16();
					
					trf_f = Tem_f_transform(tem_f);
					y = 64 - (tem - 20)*4 - trf_f;
					OLED_SetPixel(127, y, 1);
					
					if(Last_y != 0)
					{
						OLED_DrawLine(127,y,111,Last_y);
					}
					
					OLED_RefreshRAM();
					
					Last_y = y;
			
	}
}








void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	if(GPIO_Pin == KEY1_Pin)
	{
			HAL_Delay(10);
		
			sprintf(str01, "%d",tem_set);
			OLED_FullyClear();
			OLED_ShowCN(0,0,(uint8_t*)"设置");
			OLED_ShowStr(48, 24,(uint8_t*)str01, 2);
			OLED_RefreshRAM();

			while(1)
			{
				
				count=tem_set;
				
				if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
				{
					HAL_Delay(20);
					if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
					{
						HAL_Delay(300);
						if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
						{
							HAL_Delay(700);
							if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
							{
							break;
							}
						
						}
						else
						{
							if(count==50)
							{
							count=25;
							tem_set=count;
							}
							else
							{
							count=count+1;
							tem_set=count;
							}
						sprintf(str01, "%d",tem_set);
						OLED_FullyClear();
						OLED_ShowCN(0,0,(uint8_t*)"设置");
						OLED_ShowStr(48, 24,(uint8_t*)str01, 2);
						OLED_RefreshRAM();
						}
					}
				}
				
				
				
			}
	}
	
	
	if(GPIO_Pin == KEY3_Pin)
	{
		HAL_Delay(10);
		
		sprintf(str02, "%d",perd);
		OLED_FullyClear();
		OLED_ShowCN(0,0,(uint8_t*)"周期");
		OLED_ShowStr(56, 24,(uint8_t*)str02, 2);
		OLED_RefreshRAM();
		while(1)
		{
			num=perd;
			
			if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
			{
				HAL_Delay(20);
				if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
				{
					HAL_Delay(300);
					if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
					{
						HAL_Delay(700);
						if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
						{
						break;
						}
					}
					else
					{
						if(num==3)
						{
						num=1;
						perd=num;
						}
						else
						{
						num=num+1;
						perd=num;
						}
						
						sprintf(str02, "%d",perd);
						OLED_FullyClear();
						OLED_ShowCN(0,0,(uint8_t*)"周期");
						OLED_ShowStr(56, 24,(uint8_t*)str02, 2);
						OLED_RefreshRAM();
						
					}
				}
			}
		}
	}

	
	
	
	
	
	if(GPIO_Pin == KEY0_Pin)
	{
		HAL_Delay(10);

		OLED_ClearRAM();
		OLED_RefreshRAM();
		HAL_TIM_Base_Start_IT(&htim5);
		__HAL_TIM_SET_AUTORELOAD(&htim5, 10000*perd-1);
		
		while(1)
		{
			if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
			{
				HAL_Delay(20);
				if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
				{
					HAL_Delay(1000);
					if (HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin)==GPIO_PIN_RESET)
						{
							HAL_TIM_Base_Stop_IT(&htim5);
							break;
						}
					}
				}
			else
			{
				dht11_read_data(&tem,&tem_f,&hum);
			}
		}
	}



	if(GPIO_Pin == STATE_Pin){
		HAL_Delay(100);
		HAL_UART_Transmit_DMA(&huart1,(uint8_t*)"success",sizeof("success"));
		}

		
		
	if(GPIO_Pin == KEY_SET_Pin){
		recv1=tem_set;
		recv2=perd;
		At24c02_Write_Byte(0,&recv1);
		At24c02_Write_Byte(1,&recv2);
	}
	

}		



// 解析数据并赋值给变量的函数
void parseAndAssignData(char *data, int *T_emp, int *P_erd) {
    char *token;
    char *delimiter = ";";
		int t;
		int p;
    token = strtok(data, delimiter);
		if (token == NULL){

		}
    if (token != NULL) {
			t = atoi(token);
    }
    token = strtok(NULL, delimiter);
		if (token != NULL) {
			p = atoi(token);
    }
		
		if(p>=1&&p<=3&&t>=25&&t<=50){
					*P_erd = p;
					*T_emp = t;
					HAL_UART_Transmit_DMA(&huart1,(uint8_t*)"success",sizeof("success"));
					}
		
		
		else {
					HAL_UART_Transmit_DMA(&huart1,(uint8_t*)"error : temperature25-50 ; period1-3",sizeof("error : temperature25-50 ; period1-3"));
					
		}  
}				





void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(strcmp(receivedData,"set")==0)
	{
		HAL_UART_Transmit_DMA(&huart1,(uint8_t*)"temperature25-50 ; period1-3",sizeof("temperature25-50 ; period1-3"));
		
	}
		else{
		parseAndAssignData(receivedData,&tem_set,&perd);
		}
		HAL_Delay(100);
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t *)receivedData,sizeof(receivedData));
}








/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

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
  MX_USART1_UART_Init();
  MX_TIM5_Init();
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */

delay_init(84);
HAL_Delay(20);
OLED_Init();
dht11_init();
HAL_Delay(100);


OLED_FullyClear();
OLED_ShowStr(24,24,(uint8_t*)"Hello, A33",2);
OLED_RefreshRAM();
HAL_Delay(500);

HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image1);
OLED_RefreshRAM();
HAL_Delay(500);
dht11_check();
HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image1);
OLED_RefreshRAM();
HAL_Delay(500);

HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image2);
OLED_RefreshRAM();
HAL_Delay(500);
dht11_check();
HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image2);
OLED_RefreshRAM();
HAL_Delay(500);

HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_SET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image3);
OLED_RefreshRAM();
HAL_Delay(500);
dht11_check();
HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_RESET);
OLED_DrawBMP(0,0,128,64,(uint8_t*)BMP_Image3);
OLED_RefreshRAM();
HAL_Delay(500);




OLED_FullyClear();
OLED_RefreshRAM();
HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
HAL_GPIO_WritePin(LED0_GPIO_Port,LED0_Pin,GPIO_PIN_SET);


	

HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t *)receivedData,sizeof(receivedData));

At24c02_Read_Amount_Byte(0,&recv1,1);
At24c02_Read_Amount_Byte(1,&recv2,1);
tem_set = recv1;
perd = recv2;



  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
  {
		OLED_FullyClear();
		dht11_read_data(&tem,&tem_f,&hum);
		OLED_ShowCN(0,0,(uint8_t*)"温");
		OLED_ShowCN(20,0,(uint8_t*)"度");
		OLED_ShowStr(40, 0,(uint8_t*)":", 2);
		sprintf(str1, "%d",tem);
		sprintf(str2, "%d",tem_f);
		sprintf(str3, "%d",hum);
		sprintf(str4, "%d",tem_set);
		sprintf(str5, "%d",perd);
		OLED_ShowStr(60, 0,(uint8_t*)str1, 2);
		OLED_ShowStr(80, 0,(uint8_t*)".", 2);
		OLED_ShowStr(90, 0,(uint8_t*)str2, 2);
		OLED_ShowCN(110,0,(uint8_t*)"℃");
		OLED_ShowCN(0,20,(uint8_t*)"湿");
		OLED_ShowCN(20,20,(uint8_t*)"度");
		OLED_ShowStr(40, 20,(uint8_t*)":", 2);
		OLED_ShowStr(60, 20,(uint8_t*)str3, 2);
		OLED_ShowStr(80, 20,(uint8_t*)"%", 2);
		OLED_ShowCN(0,40,(uint8_t*)"设");
		OLED_ShowCN(15,40,(uint8_t*)"置");
		OLED_ShowStr(30, 40,(uint8_t*)":", 2);
		OLED_ShowStr(45, 40,(uint8_t*)str4, 2);
		OLED_ShowCN(64,40,(uint8_t*)"周");
		OLED_ShowCN(79,40,(uint8_t*)"期");
		OLED_ShowStr(94, 40,(uint8_t*)":", 2);
		OLED_ShowStr(109, 40,(uint8_t*)str5, 2);
		OLED_RefreshRAM();
		
		
		if(tem>=tem_set)
		{
		HAL_GPIO_WritePin(TMB_GPIO_Port,TMB_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_RESET);
		}
		else{
		HAL_GPIO_WritePin(TMB_GPIO_Port,TMB_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LED_RED_GPIO_Port,LED_RED_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LED_GREEN_GPIO_Port,LED_GREEN_Pin,GPIO_PIN_SET);
		}

		
		
		delay=perd*1000;
		
		HAL_Delay(delay);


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
