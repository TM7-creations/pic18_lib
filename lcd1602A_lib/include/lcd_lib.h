
#ifndef _lcd1602A_H
#define _lcd1602A_H

#include <common/include/common.h>

void delay_x10us(unsigned int ms);
void delay_x1ms(unsigned int ms);

void lcd_init(void);

void lcd_pulse_enable(void);

void lcd_send4(uint8_t pack);

void lcd_send(uint8_t byte, uint8_t is_data);

void lcd_display(uint8_t address);

void lcd_putc(char c);

void lcd_create(uint8_t* buff, uint8_t address);

void lcd_puts(uint8_t* str);

#endif