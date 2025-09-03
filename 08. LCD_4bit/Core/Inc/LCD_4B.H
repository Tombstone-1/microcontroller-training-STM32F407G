/*
 * LCD_4B.H
 *
 *  Created on: Dec 29, 2024
 *      Author: enzof
 */

#ifndef SRC_LCD_4B_H_
#define SRC_LCD_4B_H_

void lcd_init(void);
void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_string(char *);
void send_to_display(unsigned char, int);
void lcd_put_cursor(int, int);
void lcd_clear(void);


#endif /* SRC_LCD_4B_H_ */
