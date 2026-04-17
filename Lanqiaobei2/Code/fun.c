#include "headfile.h"


void led_init()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}



void led_show(uint8_t led, uint8_t mode)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	
	if(mode)
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8 << (led - 1), GPIO_PIN_SET);
	}
	
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}



void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim3)
	{
		
	}
		
}




char str1[20];
void lcd_show1()
{
		sprintf(str1, "    test   ");
	  LCD_DisplayStringLine(Line0, (uint8_t *)str1);
}


int count = 1;


char str2[20];
void lcd_show2()
{
		LCD_SetBackColor(Yellow);
		LCD_SetTextColor(Red);
		sprintf(str2, "    %d               ",count);
	  LCD_DisplayStringLine(Line1, (uint8_t *)str2);
		LCD_SetBackColor(Black);
		LCD_SetTextColor(White);
}






uint8_t B1_state;
uint8_t B1_last_state;
uint8_t B2_state;
uint8_t B2_last_state;
uint8_t B3_state;
uint8_t B3_last_state;
uint8_t B4_state;
uint8_t B4_last_state;
uint8_t long_flag;
void key_skan()
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	
	if(B1_state == 0 && B1_last_state == 1)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 0)
		{
			count++;
			TIM3->CNT = 0;
			long_flag = 0;
		}
	}
	
	if(B1_state == 0 && B1_last_state == 0)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 0)
		{
			if(TIM3->CNT >= 10000||long_flag == 1)
			{
				count++;
				long_flag = 1;
			}
		}
	}
	
	if(B1_state == 1 && B1_last_state == 0)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 1)
		{
			TIM3->CNT = 0;
			long_flag = 0;
		}
	}
	
	
	B1_last_state = B1_state;
}


uint32_t capure_value, fre, capure_value1, fre1, capure_value2, fre2;

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim17)
	{
		capure_value = HAL_TIM_ReadCapturedValue(&htim17, TIM_CHANNEL_1);
		TIM17->CNT = 0;
		fre = 1000000 / capure_value;
	}
	
	
	if(htim == &htim16)
	{
		capure_value1 = TIM16->CCR1;
		TIM16->CNT = 0;
		fre1 = 1000000 / capure_value1;
	}
	
	
	if(htim == &htim2)
	{
		capure_value2 = TIM2->CCR1;
		TIM2->CNT = 0;
		fre2 = 1000000 / capure_value2;
	}
}

//__HAL_TIM_SET_CAPTUREPOLARITY

char str3[20];
void lcd_show3()
{
	sprintf(str3, "    fre:%d   ",fre);
	LCD_DisplayStringLine(Line2, (uint8_t *)str3);
}


char str4[20];
void lcd_show4()
{
	sprintf(str4, "    fre1:%d   ",fre1);
	LCD_DisplayStringLine(Line3, (uint8_t *)str4);
}


char str5[20];
void lcd_show5()
{
	sprintf(str5, "    fre2:%d   ",fre2);
	LCD_DisplayStringLine(Line4, (uint8_t *)str5);
}


double get_vol(ADC_HandleTypeDef *hadc)
{
	HAL_ADC_Start(hadc);
	uint32_t adc_value = HAL_ADC_GetValue(hadc);
	return 3.3*adc_value/4096;
}



char str6[20];
void lcd_show6()
{
	sprintf(str6, "    vol1:%.2f   ",get_vol(&hadc2));
	LCD_DisplayStringLine(Line5, (uint8_t *)str6);
	sprintf(str6, "    vol2:%.2f   ",get_vol(&hadc1));
	LCD_DisplayStringLine(Line6, (uint8_t *)str6);
}

char str7[20];
void uart()
{
	sprintf(str7, "Lan Qiao Bei");
	HAL_UART_Transmit(&huart1, (uint8_t *)str7, sizeof(str7), HAL_MAX_DELAY);
}



////uint8_t received_data;
char received_data[20];
//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
//	if(huart == &huart1)
//	{
//		HAL_UART_Transmit(&huart1, (uint8_t *)received_data, sizeof(received_data), HAL_MAX_DELAY);
//		HAL_UART_Receive_IT(&huart1, (uint8_t *)received_data, 2);
////		HAL_UART_Transmit(&huart1, &received_data, 1, HAL_MAX_DELAY);
////		HAL_UART_Receive_IT(&huart1, &received_data, 1);
//	}
//}



void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart == &huart1)
	{
		HAL_UART_Transmit_IT(&huart1, (uint8_t *)received_data, Size);
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)received_data, sizeof(received_data));
	}
	
}

void eeprom_write(uint8_t addr, uint8_t data)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(addr);
	I2CWaitAck();
	I2CSendByte(data);
	I2CWaitAck();
	I2CStop();
}


uint8_t eeprom_read(uint8_t addr)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(addr);
	I2CWaitAck();
	I2CStop();
	
	I2CStart();
	I2CSendByte(0xa1);
	I2CWaitAck();
	uint8_t data = I2CReceiveByte();
	I2CSendNotAck();
	I2CWaitAck();
	I2CStop();
	
	return data;
}


