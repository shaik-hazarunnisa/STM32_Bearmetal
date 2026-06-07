/*
 * LCD.h
 *
 *  Created on: May 28, 2026
 *      Author: Admin
 */

#ifndef LCD_H_
#define LCD_H_


#include "stm32l476xx.h"

void LCD_Init(void);

void LCD_Command(uint8_t cmd);

void LCD_Data(uint8_t data);

void LCD_String(char *str);

void LCD_SetCursor(uint8_t row,
                   uint8_t col);

void delay_ms(uint32_t ms);




#endif /* LCD_H_ */
