#include "headfile.h"


RTC_TimeTypeDef sTime = {0};


int mode = 1;
int mod = 1;
int mo = 1;










int capured_values;
int capured_values_2;



int pwm_num = 50;
int DR = 80;
int DS = 1;



int DR1 = 80;
int DS1 = 1;
int FR1 = 2000;
int FS1 = 100;


int fre1 = 1000;
int pwm_num1 = 50;
int frequency1 = 1000;


int fre2 = 1000;
int pwm_num2 = 50;
int frequency2 = 1000;


int fre = 1000;
int FR = 2000;
int FS = 100;


void led_init()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	HAL_Delay(5);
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




void justify()
{
	if(DS > 0 && DS < (DR - 10))
	{
		DS1 = DS;
	}
	else
	{
		DS = DS1;
	}
	if(FS > 0 && FS < (FR - 1000))
	{
		FS1 = FS;
	}
	else
	{
		FS = FS1;
	}
	if(DR > 10)
	{
		DR1 = DR;
	}
	else
	{
		DR = DR1;
	}
	if(FR > 1000)
	{
		FR1 = FR;
	}
	else
	{
		FR = FR1;
	}
}








uint8_t B1_state;
uint8_t B1_last_state;
uint8_t B2_state;
uint8_t B2_last_state;
uint8_t B3_state;
uint8_t B3_last_state;
uint8_t B4_state;
uint8_t B4_last_state;
void key_skan()
{

	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_last_state == 1)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 0)
		{
			if (mod == 3)
			{
				mod = 1;
			}
			else
			{
				mod++;
			}
		}
	}
	B1_last_state = B1_state;
	
	
	
	
	
	
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_last_state == 1)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == 0)
		{
			if(mod == 3)
			{
				if (mo == 4)
				{
					mo = 1;
				}
				else
				{
					mo++;
				}
			}
			if(mod == 1)
			{
				if(mode == 1)
				{
					mode = 0;
				}
				else
				{
					mode = 1;
				}
			}
		}
	}
	B2_last_state = B2_state;
	
	
	
	
	

	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_last_state == 1)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == 0)
		{
			if(mod == 3)
			{
				if(mo == 1)
				{
					DS++;
				}
				if(mo == 2)
				{
					DR+=10;
				}
				if(mo == 3)
				{
					FS+=100;
				}
				if(mo == 4)
				{
					FR+=1000;
				}
			}
			
			
		}
	}
	B3_last_state = B3_state;
	
	
	
	
	

	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_last_state == 1)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == 0)
		{
			if(mo == 1)
			{
				DS--;
			}
			if(mo == 2)
			{
				DR-=10;
			}
			if(mo == 3)
			{
				FS-=100;
			}
			if(mo == 4)
			{
				FR-=1000;
			}
			
			
		}
	}
	B4_last_state = B4_state;
	
}









void DS_adjust()
{
	
}



void DR_adjust()
{
	
}


void pwm_adjust()
{
	int temp;
	temp = (DR - 10) / DS + 1;
	int rang = capured_values / (4096 / temp) - 1;
	pwm_num = rang * DS + 10;
}


void pwm_output()
{
	HAL_TIM_PWM_Init(&htim17);
	TIM17->CCR1 = pwm_num;
	HAL_TIM_PWM_Start(&htim17, TIM_CHANNEL_1);
}






void FS_adjust()
{
	
}



void FR_adjust()
{
	
}


void fre_adjust()
{
	int temp;
	temp = (FR - 1000) / FS + 1;
	int rang = capured_values_2 / (4096 / temp) - 1;
	fre = rang * FS + 1000;
}




int capture;
int frequency;

void fre_capture()
{
	capture = HAL_TIM_ReadCapturedValue(&htim8, TIM_CHANNEL_1);
	TIM8->CNT = 0;
	frequency = 80000000 / (80 * 1000 * capture);
}

//void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
//{
//	if(htim == &htim8)
//	{
//		
//	}
//}




void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim4)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		if(mod == 1)
		{
			char str1[20];
			sprintf(str1, "       PWM          ");
			LCD_DisplayStringLine(Line1, (uint8_t *)str1);
			char str3[20];
			sprintf(str3, "   CF=%dHz       ",fre);
			LCD_DisplayStringLine(Line3, (uint8_t *)str3);
			char str4[20];
			sprintf(str4, "   CD=%d%%      ",pwm_num);
			LCD_DisplayStringLine(Line4, (uint8_t *)str4);
			char str5[20];
			sprintf(str5, "   DF=%dHz      ",frequency);
			LCD_DisplayStringLine(Line5, (uint8_t *)str5);
			char str6[20];
			if(mode)
			{
				sprintf(str6, "   ST=UNLOCK");
			}
			else
			{
				sprintf(str6, "   ST=LOCK");
			}
			LCD_DisplayStringLine(Line6, (uint8_t *)str6);
			char str7[20];
			sprintf(str7, "   %2dH%2dM%2dS  ",sTime.Hours,sTime.Minutes,sTime.Seconds);
			LCD_DisplayStringLine(Line7, (uint8_t *)str7);
		}
		
		if(mod == 2)
		{
			char str1[20];
			sprintf(str1, "       RECD         ");
			LCD_DisplayStringLine(Line1, (uint8_t *)str1);
			char str3[20];
			sprintf(str3, "   CF=%dHz       ",fre2);
			LCD_DisplayStringLine(Line3, (uint8_t *)str3);
			char str4[20];
			sprintf(str4, "   CD=%d%%      ",pwm_num2);
			LCD_DisplayStringLine(Line4, (uint8_t *)str4);
			char str5[20];
			sprintf(str5, "   DF=%dHz      ",frequency2);
			LCD_DisplayStringLine(Line5, (uint8_t *)str5);
			char str6[20];
			sprintf(str6, "   XF=%dHz      ",(fre2 - frequency2));
			LCD_DisplayStringLine(Line6, (uint8_t *)str6);
			char str7[20];
			sprintf(str7, "   %2dH%2dM%2dS  ",sTime.Hours,sTime.Minutes,sTime.Seconds);
			LCD_DisplayStringLine(Line7, (uint8_t *)str7);
		}
		
		
		if(mod == 3)
		{
			char str1[20];
			sprintf(str1, "       PARA         ");
			LCD_DisplayStringLine(Line1, (uint8_t *)str1);
			char str3[20];
			sprintf(str3, "   DS=%d%%       ",DS);
			LCD_DisplayStringLine(Line3, (uint8_t *)str3);
			char str4[20];
			sprintf(str4, "   DR=%d%%      ",DR);
			LCD_DisplayStringLine(Line4, (uint8_t *)str4);
			char str5[20];
			sprintf(str5, "   FS=%dHz      ",FS);
			LCD_DisplayStringLine(Line5, (uint8_t *)str5);
			char str6[20];
			sprintf(str6, "   FR=%dHz      ",FR);
			LCD_DisplayStringLine(Line6, (uint8_t *)str6);
		}
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		
	}
}
	
	

void wrong()
{
	if(fre - frequency > 1000 || fre - frequency < -1000)
	{
		led_show(3,1);
		fre = fre1;
		frequency = frequency1;
		pwm_num = pwm_num1;
		fre2 = fre1;
		frequency2 = frequency1;
		pwm_num2 = pwm_num1;
	}
	else
	{
		led_show(3,0);
		fre1 = fre;
		frequency1 = frequency;
		pwm_num1 = pwm_num;
	}
}














void lcd_show0()
{
//	LCD_Clear(Black);
	
}



