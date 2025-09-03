/*
 * LCD_4B.h
 *
 *  Created on: Jan 18, 2025
 *      Author: enzof
 */

#ifndef INC_LCD_4B_H_
#define INC_LCD_4B_H_

#define RS_PORT	GPIOA
#define EN_PORT	GPIOA
#define DATA_PORT GPIOA

#define RS	GPIO_PIN_2
#define	EN	GPIO_PIN_3
#define D4	GPIO_PIN_4
#define D5	GPIO_PIN_5
#define D6	GPIO_PIN_6
#define D7	GPIO_PIN_7

void lcd_init();
void lcd_clear();
void lcd_put_cursor(unsigned int row, unsigned int col);
void lcd_string(char *str);

void lcd_cmd(unsigned char cmd);
void lcd_print(unsigned char data);
void lcd_display(unsigned char cmd_dat, unsigned int rs);

#endif /* INC_LCD_4B_H_ */
