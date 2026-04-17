// ax_delay.c
#include "ax_delay.h"

void AX_Delayus(uint32_t us) {
  uint32_t ticks = us * (SystemCoreClock / 1000000 / 8);  // 8分频
  SysTick->LOAD = ticks - 1;
  SysTick->VAL = 0;
  SysTick->CTRL = SysTick_CTRL_ENABLE_Msk;
  while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
  SysTick->CTRL = 0;
}
