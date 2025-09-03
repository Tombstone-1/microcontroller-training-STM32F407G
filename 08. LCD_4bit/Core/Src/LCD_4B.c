/*
 * LCD_4B.c
 *
 *  Created on: Dec 29, 2024
 *      Author: enzof
 */
#include "stm32f4xx_hal.h"
#include "LCD_4B.H"

#define rs_pin	GPIO_PIN_1
#define rw_pin	GPIO_PIN_2
#define en_pin	GPIO_PIN_3

void lcd_init(void){

	lcd_cmd(0x02);
	lcd_cmd(0x28);
	lcd_cmd(0x0E);
	lcd_cmd(0x01);
	lcd_cmd(0x06);
	lcd_cmd(0x80);

}

void lcd_cmd(unsigned char cmd){

	unsigned char temp;

	temp = (cmd & 0xF0);	// higher nibble
	send_to_display(temp, 0);

	temp = (cmd & 0x0F);	// lower nibble
	temp = temp << 4;
	send_to_display(temp, 0);

}

void lcd_data(unsigned char data){

	unsigned char temp;

	temp = (data & 0xF0);	// higher nibble
	send_to_display(temp, 1);

	temp = (data & 0x0F);	// lower nibble
	temp = temp << 4;
	send_to_display(temp, 1);

}

void lcd_string(char *msg){

	while(*msg != '\0'){
		lcd_data(*msg);
		msg++;
	}

}

void send_to_display(unsigned char cmd_data, int rs){

	GPIOA->ODR = cmd_data;

	HAL_GPIO_WritePin(GPIOA, rs_pin, rs);
	HAL_GPIO_WritePin(GPIOA, rw_pin, 0);
	HAL_GPIO_WritePin(GPIOA, en_pin, 1);
	HAL_Delay(10);
	HAL_GPIO_WritePin(GPIOA, en_pin, 0);

}

void lcd_put_cursor(int row, int col){

	switch(row){
		case 0: col |= 0x80;
		break;

		case 1: col |= 0xC0;
		break;
	}
	lcd_cmd(col);

}

void lcd_clear(void){
	lcd_cmd(0x01);
}
