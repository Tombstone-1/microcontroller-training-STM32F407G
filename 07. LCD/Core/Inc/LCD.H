/*
 * LCD.H
 *
 *  Created on: Dec 29, 2024
 *      Author: enzof
 */

#ifndef SRC_LCD_H_
#define SRC_LCD_H_

void lcd_init(void);
void lcd_string(char *);
void lcd_cmd(unsigned char);
void lcd_print(unsigned char);
void lcd_put_cursor(int , int);
void lcd_clear(void);


#endif /* SRC_LCD_H_ */
