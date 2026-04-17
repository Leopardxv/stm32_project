#ifndef _fun_h
#define _fun_h

#include "stm32g4xx.h"                  // Device header


extern int pwm_num;
extern int fre;
extern int mode;
extern int mod;
extern int capured_values;
extern int capured_values_2;
extern int frequency;

void lcd_show0(void);
void led_init(void);
void led_show(uint8_t led, uint8_t mode);
void key_skan(void);
void pwm_output(void);
void pwm_adjust(void);
void DR_adjust(void);
void DS_adjust(void);
void fre_adjust(void);
void FR_adjust(void);
void FS_adjust(void);
void fre_capture(void);
void justify(void);
void wrong(void);
#endif
