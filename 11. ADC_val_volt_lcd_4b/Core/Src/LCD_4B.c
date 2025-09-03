/*
 * LCD_4B.c
 *
 *  Created on: Jan 18, 2025
 *      Author: Aurorian
 */

#include "stm32f4xx_hal.h"
#include "LCD_4B.h"

void lcd_init(){

	lcd_cmd(0x02);	// 4 bit mode
	lcd_cmd(0x28);	// 4 bit mode font matrix
	lcd_cmd(0x0E); 	// turn on display steady cursor
	lcd_cmd(0x06);	// increment cursor
	lcd_cmd(0x01);	// clear display

}

void lcd_clear(){

	lcd_cmd(0x01);
}

void lcd_string(char *str){

	while(*str != '\0'){
		lcd_print(*str);
		str++;
	}
}

void lcd_put_cursor(unsigned int row, unsigned int col){

	switch(row){
		case 0: col |= 0x80;
		break;

		case 1: col |= 0xC0;
		break;
	}

	lcd_cmd(col);
}

void lcd_cmd(unsigned char cmd){

	unsigned char temp;

	// why lowering higher nibble? bcoz in lcd_display() we mapping 3 2 1 0 bit in same way.
	// if used higher nibble without lower then array need map from 7 6 5 4.

	temp = ((cmd >> 4) & 0x0F);		// higher nibble
	lcd_display(temp, 0);

	temp = (cmd & 0x0F);		// lower nibble
	lcd_display(temp, 0);
}

void lcd_print(unsigned char data){

	unsigned char temp;

	temp = ((data >> 4) & 0x0F);	// higher nibble
	lcd_display(temp, 1);

	temp = (data & 0x0F);	// lower nibble
	lcd_display(temp, 1);

}

void lcd_display(unsigned char cmd_dat, unsigned int rs){

	HAL_GPIO_WritePin(RS_PORT, RS, rs);

	//GPIOA->ODR |= (cmd_dat << 4);

	HAL_GPIO_WritePin(DATA_PORT, D7, ((cmd_dat >> 3) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D6, ((cmd_dat >> 2) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D5, ((cmd_dat >> 1) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D4, ((cmd_dat >> 0) & 0x01));

	HAL_GPIO_WritePin(EN_PORT, EN, 1);
	HAL_Delay(80);
	HAL_GPIO_WritePin(EN_PORT, EN, 0);
}
