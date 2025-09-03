/*
 * LCD_4B.c
 *
 *  Created on: Jan 15, 2025
 *      Author: enzof
 */

/* include this or else you'll get implicit function warning
 * in your own function and HAL function respectively
 * */

#include "LCD_4B.h"
#include "stm32f4xx_hal.h"

#define RS_PORT	GPIOA
#define EN_PORT	GPIOA
#define DATA_PORT GPIOA

#define RS	GPIO_PIN_2
#define	EN	GPIO_PIN_3
#define D4	GPIO_PIN_4
#define D5	GPIO_PIN_5
#define D6	GPIO_PIN_6
#define D7	GPIO_PIN_7


void lcd_init(){

	lcd_cmd(0x0E);
	lcd_cmd(0x01);
	lcd_cmd(0x02);	// 4 bit mode
	lcd_cmd(0x28);	// 4 bit mode font
	lcd_cmd(0x06);
	lcd_cmd(0x80);

}

void lcd_clear(){
	lcd_cmd(0x01);
}

void lcd_string(unsigned char *msg){

	while(*msg != '\0'){
		lcd_print(*msg);
		msg++;
	}
}

void lcd_set_cursor(int row, int col){

	switch(row){
		case 0 : col |= 0x80;
		break;

		case 1 : col |= 0xC0;
		break;
	}
	lcd_cmd(col);
}

void lcd_cmd(char cmd){

	/////// first options ////////
	/*GPIOA->ODR &= ~0x000F; // Clear D4-D7
	GPIOA->ODR = (GPIOA->ODR & ~0x000F) | (cmd & 0xF0); // Send upper 4 bits
	GPIOA->ODR = (GPIOA->ODR & ~0x000F) | ((cmd << 4) & 0xF0); // Send lower 4 bits
	*/

	////// second options //////////
	char send_cmd;

	send_cmd = ((cmd >> 4) & 0x0F);		// Higher nibble
	send_display(0, send_cmd);

	send_cmd = (cmd & 0x0F);		// lower nibble
	send_display(0, send_cmd);

}

void lcd_print(char data){

	/////// first options ////////
	/*GPIOB->ODR &= ~0x000F; // Clear D4-D7
	GPIOB->ODR = (GPIOB->ODR & ~0x000F) | (data & 0xF0); // Send upper 4 bits
	GPIOB->ODR = (GPIOB->ODR & ~0x000F) | ((data << 4) & 0xF0); // Send lower 4 bits
	*/

	////// second options //////////
	char send_data;

	send_data = ((data >> 4) & 0x0F); // Higher nibble
	send_display(1, send_data);

	send_data = (data & 0x0F);		// lower nibble
	send_display(1, send_data);

}

void send_display(int rs, char c_data){

	HAL_GPIO_WritePin(RS_PORT, RS, rs);

	/* Write the data to the respective pin */
	HAL_GPIO_WritePin(DATA_PORT, D7, ((c_data >> 3) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D6, ((c_data >> 2) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D5, ((c_data >> 1) & 0x01));
	HAL_GPIO_WritePin(DATA_PORT, D4, ((c_data >> 0) & 0x01));

	HAL_GPIO_WritePin(EN_PORT, EN, GPIO_PIN_SET);
	HAL_Delay(50);
	HAL_GPIO_WritePin(EN_PORT, EN, GPIO_PIN_RESET);

}

