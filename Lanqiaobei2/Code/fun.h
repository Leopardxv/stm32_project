#ifndef _fun_h
#define _fun_h

#include "stm32g4xx.h"                  // Device header

extern char received_data[20];
//extern uint8_t received_data;

void led_init(void);
void led_show(uint8_t led, uint8_t mode);
void lcd_show1(void);
void lcd_show2(void);
void lcd_show3(void);
void lcd_show4(void);
void lcd_show5(void);
void lcd_show6(void);
void key_skan(void);
double get_vol(ADC_HandleTypeDef *hadc);
void uart(void);
void eeprom_write(uint8_t addr, uint8_t data);
uint8_t eeprom_read(uint8_t addr);

#endif
