// ax_ps2.h（保持结构体不变，仅修改头文件）
#ifndef __AX_PS2_H
#define __AX_PS2_H
#include "stm32f4xx_hal.h"

typedef struct {
  uint8_t mode;
  uint8_t btn1;
  uint8_t btn2;
  uint8_t RJoy_LR;
  uint8_t RJoy_UD;
  uint8_t LJoy_LR;
  uint8_t LJoy_UD;
} JOYSTICK_TypeDef;

void AX_PS2_Init(void);
void AX_PS2_ScanKey(JOYSTICK_TypeDef* JoystickStruct);

#endif
