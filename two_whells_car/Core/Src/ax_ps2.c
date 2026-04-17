// ax_ps2.c（替换GPIO和延时）
#include "ax_ps2.h"
#include "ax_delay.h"

// 替换为HAL库GPIO操作
#define DI()     HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4)
#define CMD_H()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)
#define CMD_L()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET)
#define CS_H()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET)
#define CS_L()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET)
#define CLK_H()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET)
#define CLK_L()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET)

const uint8_t PS2_cmnd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static uint8_t PS2_data[9] = {0};

void AX_PS2_Init(void) {
	// CubeMX已配置GPIO，此处仅初始化电平
	CS_H();
	CLK_H();
	CMD_H();
}

static uint8_t PS2_ReadWriteData(uint8_t data) {
	uint8_t ref, res = 0;
	for (ref = 0x01; ref > 0; ref <<= 1) {
		CLK_L();
		if (ref & data) CMD_H();
		else CMD_L();
		AX_Delayus(16);  // 复用移植后的微秒延时
		CLK_H();
		if (DI()) res |= ref;
		AX_Delayus(16);
	}
	CMD_H();
	return res;
}

void AX_PS2_ScanKey(JOYSTICK_TypeDef *JoystickStruct) {
	uint8_t i;
	CS_L();
	for (i = 0; i < 9; i++) {
		PS2_data[i] = PS2_ReadWriteData(PS2_cmnd[i]);
		AX_Delayus(16);
	}
	CS_H();
	// 数据解析（保持原逻辑）
	JoystickStruct->mode = PS2_data[1];
	JoystickStruct->btn1 = ~PS2_data[3];
	JoystickStruct->btn2 = ~PS2_data[4];
	JoystickStruct->RJoy_LR = PS2_data[5];
	JoystickStruct->RJoy_UD = PS2_data[6];
	JoystickStruct->LJoy_LR = PS2_data[7];
	JoystickStruct->LJoy_UD = PS2_data[8];
}
