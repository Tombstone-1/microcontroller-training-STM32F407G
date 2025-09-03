/*
* LCD_4B.h
 *
 *  Created on: Jan 15, 2025
 *      Author: enzof
 */

#ifndef INC_LCD_4B_H_
#define INC_LCD_4B_H_

void lcd_init();
void lcd_clear();
void lcd_string(unsigned char *msg);
void lcd_set_cursor(int row, int col);

void lcd_cmd(char cmd);
void lcd_print(char data);
void send_display(int rs, char c_data);

#endif /* INC_LCD_4B_H_ */
