/*
 * lcd4B_i2c.c
 *
 *  Created on: Feb 10, 2025
 *      Author: enzof
 */

#include "stm32f4xx_hal.h"
#include "lcd4B_i2c.h"

// A0 A1 A2 all High, see pcf8574 -> datasheet 7.3.3 address reference i2c 8 bit write address.
//#define slaveAddress 0x4E
#define slaveAddress (0x27 << 1) // not mentioned in datasheet, but i2c scanner found this.

// must import needed , if not here i2c command won't get recognize.
extern I2C_HandleTypeDef hi2c1;

void lcd_init(void){

/******* POWER UP SEQUENCE (8 bit to 4 bit) **********/
	HAL_Delay(50);

	lcd_cmd(0x03);	// reset lcd
	HAL_Delay(5);

	lcd_cmd(0x03);
	HAL_Delay(5);

	lcd_cmd(0x03);
	HAL_Delay(1);

	lcd_cmd(0x02);
	HAL_Delay(1);
/**********************************************/
	lcd_cmd(0x28); 	// use 4 bit mode font.
	lcd_cmd(0x0E);	// display on flat cursor
	lcd_cmd(0x01);	// clear screen
	lcd_cmd(0x06);	// increment mode.

/****** control set of lcd command ***********/
//	lcd_cmd(0x0C);	// display on
//	lcd_cmd(0x08);	// display off
//	lcd_cmd(0x08);	// backlight on
//	lcd_cmd(0x00);	// backlight off

}

void lcd_clear(){
	lcd_cmd(0x01);
	HAL_Delay(5);
}

void lcd_string(char *str){

	while(*str != '\0'){
		lcd_print(*str);
		str++;
	}
}

void lcd_set_cursor(uint8_t row, uint8_t col){

	switch(row){
		case 0: col |= 0x80;
		break;

		case 1: col |= 0xC0;
		break;
	}

	lcd_cmd(col);
}

void lcd_cmd(uint8_t cmd) {
	uint8_t higher_cmd, lower_cmd;
	uint8_t cmd_array[4];

	higher_cmd = (cmd & 0xF0);	// send first higher nibble
	lower_cmd = (cmd & 0x0F) << 4;	// send lower nibble.

	/********* See Datasheet of PCF 8574 for P3 -- P0 info **************/

	cmd_array[0] = higher_cmd | 0x0C;	// p3-led = 1, p2-en = 1, p1-rw = 0, p0-rs = 0 -> bxxxx 1100.
	cmd_array[1] = higher_cmd | 0x08;	// p3-led = 1, p2-en = 0, p1-rw = 0, p0-rs = 0 -> bxxxx 1000.

	// MSB are send using enable pin strobing, now do same for LSB pins.

	cmd_array[2] = lower_cmd | 0x0C;	// p3-led = 1, p2-en = 1, p1-rw = 0, p0-rs = 0 -> bxxxx 1100.
	cmd_array[3] = lower_cmd | 0x08;	// p3-led = 1, p2-en = 0, p1-rw = 0, p0-rs = 0 -> bxxxx 1000.

	/*************** END **********************/
	HAL_I2C_Master_Transmit(&hi2c1, slaveAddress, (uint8_t*)cmd_array, 4, 100);		// sending via array is kinda faster than conventional writing multiple write function for i2c.
	HAL_Delay(2);	// small delay for proper execution.

}

void lcd_print(uint8_t data){
	uint8_t higher_data, lower_data;
	uint8_t data_array[4];

	higher_data = (data & 0xF0);	// send first higher nibble.
	lower_data = (data & 0x0F) << 4;	// sens last lower nibble.

	/********* See Datasheet of PCF 8574 for P3 -- P0 info **************/

	data_array[0] = higher_data | 0x0D;	// p3-led = 1, p2-en = 1, p1-rw = 0, p0-rs = 1 -> bxxxx 1101.
	data_array[1] = higher_data | 0x09;	// p3-led = 1, p2-en = 0, p1-rw = 0, p0-rs = 1 -> bxxxx 1001.

	// MSB are send using enable pin strobing, now do same for LSB pins.

	data_array[2] = lower_data | 0x0D;	// p3-led = 1, p2-en = 1, p1-rw = 0, p0-rs = 1 -> bxxxx 1101.
	data_array[3] = lower_data | 0x09;	// p3-led = 1, p2-en = 0, p1-rw = 0, p0-rs = 1 -> bxxxx 1001.

	/*************** END **********************/
	HAL_I2C_Master_Transmit(&hi2c1, slaveAddress, (uint8_t*)data_array, 4, 100);
	HAL_Delay(2);
}
