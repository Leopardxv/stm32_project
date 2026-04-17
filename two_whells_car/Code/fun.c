#include "headfile.h"

extern int Target_Speed,Target_turn;
extern float Turn_Kd;
extern uint8_t stop;
extern float distance;
extern uint32_t counter;
extern int echo;

// 发送2个浮点数
void VOFA_Send_CSV(float temp1, float temp2) {
    char send_buf[500];
    sprintf(send_buf, "%.2f,%.2f\n", temp1, temp2);
		while (HAL_UART_GetState(&huart1) == HAL_UART_STATE_BUSY_TX) {}
  	if(HAL_GPIO_ReadPin(STATE_GPIO_Port, STATE_Pin) == 1)
		{
			HAL_UART_Transmit_DMA(&huart1, (uint8_t *)send_buf, strlen(send_buf));
		}
}


int decode_pid(const char* input, float* kp1, float* kd1, float* kp2, float* kp3, float* kd3) {
    if (input == NULL) return 0;

    const char* colon = strchr(input, ':');  // 找到冒号位置
    if (colon == NULL) return 0;  // 无冒号，格式错误

    float val;
    if (sscanf(colon + 1, "%f", &val) != 1) return 0;  // 解析数值失败

    // 按前缀匹配，赋值给对应变量（前缀可根据你的实际需求修改）
    if (strncmp(input, "Kp1", 3) == 0 && kp1 != NULL) 
		{
			*kp1 = val;
			return 1;
    } 
		else if (strncmp(input, "Kd1", 3) == 0 && kd1 != NULL) 
		{
        *kd1 = val;
        return 1;
    }
		else if (strncmp(input, "Kp2", 3) == 0 && kp2 != NULL) 
		{
        *kp2 = val;
        return 1;
    }
		else if (strncmp(input, "Kp3", 3) == 0 && kp3 != NULL) 
		{
        *kp3 = val;
        return 1;
    }
		else if (strncmp(input, "Kd3", 3) == 0 && kd3 != NULL) 
		{
        *kd3 = val;
        return 1;
    }

    return 0;  // 无匹配前缀
}



void tracking_detect(int x1, int x2, int x3, int x4, int x5, int x6, int x7, int x8)  // 只使用6个通道
{
	if(echo)
	{
		return;
	}
	echo = 0;
	float deltx;
	deltx = (-(x1 * (-4.0) + x2 * (-3.0) + x3 * (-2.0) + x4 * (-1.0) + x5 * .0 + x6 * 2.0 + x7 * 3.0 + x8 * 4.0)) / (8.0 - (x1 + x2 + x3 + x4 + x5 + x6 + x7 + x8) * 1.0);
	if (deltx == 0)
	{
		Target_Speed++;
		Target_turn = 0;
		Turn_Kd = 0.8;
	}
	if (deltx > 0)
	{
		Target_Speed--;
		Target_turn = (int)(deltx * 100.0 / 4.0);
		Turn_Kd = 0.8 - deltx * 0.1;
	}
	if (deltx < 0)
	{
		Target_Speed--;
		Target_turn = (int)(deltx * 100.0 / 4.0);
		Turn_Kd = 0.8 + deltx * 0.1;
	}
	
	if (deltx <= -1)
	{
		HAL_GPIO_WritePin(LED_LEFT_GPIO_Port, LED_LEFT_Pin, GPIO_PIN_SET);
	}
	else if (deltx >= 1)
	{
		HAL_GPIO_WritePin(LED_RIGHT_GPIO_Port, LED_RIGHT_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(LED_LEFT_GPIO_Port, LED_LEFT_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LED_RIGHT_GPIO_Port, LED_RIGHT_Pin, GPIO_PIN_RESET);
	}
	
	//其它情况保持上个状态
	if(Target_Speed > 12)
	{
		Target_Speed = 12;
	}
	if(Target_Speed <= 3)
	{
		Target_Speed = 3;
	}
	if(Target_turn > 50)
	{
		Target_turn = 50;
	}
	if(Target_turn < -50)
	{
		Target_turn = -50;
	}

	if(x1 == 1 && x2 == 1 && x3 == 1 &&  x4 == 1  && x5 == 1 && x6  == 1 && x7 == 1 && x8 == 1)
	{
		Target_Speed = -10;
		Target_turn = 0;
		Turn_Kd = 0.8;
	}
	else if(x1 == 1 && x2 == 1 && x5 == 0 && x6  == 0 && x7 == 0 && x8 == 0)
	{
		Target_Speed = 0;
		Target_turn = 75;
		Turn_Kd = 0;
	}
	else if(x1 == 0 && x2 == 0 && x3 == 0 &&  x4 == 0 && x7 == 1 && x8 == 1)
	{
		Target_Speed = 0;
		Target_turn = -75;
		Turn_Kd = 0;
	}
	else if(x1 == 0 && x2 == 0 && x3 == 0 &&  x4 == 0 && x5 == 0 && x6  == 0 && x7 == 0 && x8 == 0)
	{
		Target_Speed = 0;
		Target_turn = 0;
		Turn_Kd = 0.8;
		stop = 1;
	}
	return;
}

