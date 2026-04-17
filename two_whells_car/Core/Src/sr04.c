#include "sr04.h"
#include "pid.h"
#include "fun.h"
#include "ax_ps2.h"
#include "ax_delay.h"
#include "bsp_IR_i2c.h"

extern JOYSTICK_TypeDef my_joystick;
extern int wait;
uint8_t ir_x1,ir_x2,ir_x3,ir_x4,ir_x5,ir_x6,ir_x7,ir_x8;
uint8_t is_start = 0;
uint16_t count;
uint16_t num = 1;
float distance;
extern uint16_t value;
extern float voltage;
extern TIM_HandleTypeDef htim9;
extern ADC_HandleTypeDef hadc1;
extern int Vertical_out,Velocity_out,Turn_out,Target_Speed,Target_turn,MOTO1,MOTO2;
extern float Med_Angle;

void RCCdelay_us(uint32_t udelay)
{
  __IO uint32_t Delay = udelay * 84 / 8;//(SystemCoreClock / 8U / 1000000U)
    //见stm32f1xx_hal_rcc.c -- static void RCC_Delay(uint32_t mdelay)
  do
  {
    __NOP();
  }
  while (Delay --);
}

void GET_Distance(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_SET);
	RCCdelay_us(12);
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_3)
	{
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_SET)
		{
			__HAL_TIM_SetCounter(&htim9,0);
			HAL_TIM_Base_Start(&htim9);
		}
		else
		{
			HAL_TIM_Base_Stop(&htim9);
			count=__HAL_TIM_GetCounter(&htim9);
			distance=count*0.017;
		}
	}
	
	
	if(GPIO_Pin==GPIO_PIN_15)
	{
		Control();
		deal_IRdata(&ir_x1,&ir_x2,&ir_x3,&ir_x4,&ir_x5,&ir_x6,&ir_x7,&ir_x8);
		
		if(num >= 10)
		{
			num = 1;
			GET_Distance();
			VOFA_Send_CSV(Med_Angle, Vertical_out);
			AX_PS2_ScanKey(&my_joystick);
			// 判断是否开始巡线
			if(my_joystick.btn1 == 8 && my_joystick.mode == 115)
			{
				is_start = 1;
			}
			if(my_joystick.btn1 == 1 && my_joystick.mode == 115)
			{
				is_start = 0;
			}
			
			if(wait != 0)
			{
				wait++;
				if(wait >= 45)
				{
					wait = 0;
				}
			}
			
		}
		else
		{
			num++;
		}
	}

}
