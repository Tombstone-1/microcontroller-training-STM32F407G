/*
 * lcd4B_i2c.h
 *
 *  Created on: Feb 10, 2025
 *      Author: enzof
 */

#ifndef INC_LCD4B_I2C_H_
#define INC_LCD4B_I2C_H_

void lcd_init(void);
void lcd_clear(void);
void lcd_string(char *str);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_cmd(uint8_t cmd);
void lcd_print(uint8_t data);
//void I2C_write(uint8_t cmd_data);


#endif /* INC_LCD4B_I2C_H_ */
