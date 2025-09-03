/*
 * LCD.c
 *
 *  Created on: Dec 29, 2024
 *      Author: enzof
 */

#include "LCD.H"
#include "stm32f4xx_hal.h"	// if not included , HAL code will give errors.

#define RS_Pin GPIO_PIN_0
#define RW_Pin GPIO_PIN_1
#define EN_Pin GPIO_PIN_2

void lcd_init(void){

	lcd_cmd(0x0E);
	lcd_cmd(0x01);
	lcd_cmd(0x38);
	lcd_cmd(0x06);
	lcd_cmd(0x80);

}

void lcd_cmd(unsigned char cmd){

	GPIOA->ODR = cmd;

	HAL_GPIO_WritePin(GPIOC, RS_Pin|RW_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC,EN_Pin, GPIO_PIN_SET);
	HAL_Delay(100);
	HAL_GPIO_WritePin(GPIOC,EN_Pin, GPIO_PIN_RESET);

}

void lcd_print(unsigned char data){

	GPIOA->ODR = data;

	HAL_GPIO_WritePin(GPIOC, RW_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOC,RS_Pin|EN_Pin, GPIO_PIN_SET);
	HAL_Delay(100);
	HAL_GPIO_WritePin(GPIOC,EN_Pin, GPIO_PIN_RESET);

}

void lcd_string(char *msg){

	while(*msg != '\0'){
		lcd_print(*msg);
		msg++;
	}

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
