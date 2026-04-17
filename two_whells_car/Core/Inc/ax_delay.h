// ax_delay.h
#ifndef __AX_DELAY_H
#define __AX_DELAY_H
#include "stm32f4xx_hal.h"

void AX_Delayus(uint32_t us);  // 微秒延时
#define AX_Delayms(ms) HAL_Delay(ms)  // 毫秒延时复用HAL库

#endif
