/*
 * LCD.c
 *
 *  Created on: May 28, 2026
 *      Author: Admin
 */
#include "LCD.h"

/************* LCD PINS *************/

#define RS_HIGH()   GPIOB->ODR |=  (1 << 0)
#define RS_LOW()    GPIOB->ODR &= ~(1 << 0)

#define EN_HIGH()   GPIOB->ODR |=  (1 << 1)
#define EN_LOW()    GPIOB->ODR &= ~(1 << 1)

/************* DELAY *************/

void delay_ms(uint32_t ms)
{
    for(uint32_t i = 0; i < ms * 4000; i++);
}

/************* ENABLE PULSE *************/

void LCD_EnablePulse(void)
{
    EN_HIGH();

    delay_ms(1);

    EN_LOW();

    delay_ms(1);
}

/************* SEND 4 BITS *************/

void LCD_Send4Bits(uint8_t data)
{
    if(data & (1 << 0))
        GPIOB->ODR |= (1 << 2);
    else
        GPIOB->ODR &= ~(1 << 2);

    if(data & (1 << 1))
        GPIOB->ODR |= (1 << 10);
    else
        GPIOB->ODR &= ~(1 << 10);

    if(data & (1 << 2))
        GPIOA->ODR |= (1 << 8);
    else
        GPIOA->ODR &= ~(1 << 8);

    if(data & (1 << 3))
        GPIOA->ODR |= (1 << 9);
    else
        GPIOA->ODR &= ~(1 << 9);

    LCD_EnablePulse();
}

/************* SEND COMMAND *************/

void LCD_Command(uint8_t cmd)
{
    RS_LOW();

    LCD_Send4Bits(cmd >> 4);

    LCD_Send4Bits(cmd & 0x0F);

    delay_ms(2);
}

/************* SEND DATA *************/

void LCD_Data(uint8_t data)
{
    RS_HIGH();

    LCD_Send4Bits(data >> 4);

    LCD_Send4Bits(data & 0x0F);

    delay_ms(2);
}

/************* LCD INIT *************/

void LCD_Init(void)
{
    /******** ENABLE CLOCK ********/

    RCC->AHB2ENR |= (1 << 0);

    RCC->AHB2ENR |= (1 << 1);

    /******** GPIO OUTPUT MODE ********/

    GPIOB->MODER &= ~(3 << (0 * 2));
    GPIOB->MODER |=  (1 << (0 * 2));

    GPIOB->MODER &= ~(3 << (1 * 2));
    GPIOB->MODER |=  (1 << (1 * 2));

    GPIOB->MODER &= ~(3 << (2 * 2));
    GPIOB->MODER |=  (1 << (2 * 2));

    GPIOB->MODER &= ~(3 << (10 * 2));
    GPIOB->MODER |=  (1 << (10 * 2));

    GPIOA->MODER &= ~(3 << (8 * 2));
    GPIOA->MODER |=  (1 << (8 * 2));

    GPIOA->MODER &= ~(3 << (9 * 2));
    GPIOA->MODER |=  (1 << (9 * 2));

    delay_ms(50);

    /******** LCD INIT SEQUENCE ********/

    RS_LOW();

    LCD_Send4Bits(0x03);

    delay_ms(5);

    LCD_Send4Bits(0x03);

    delay_ms(5);

    LCD_Send4Bits(0x03);

    delay_ms(5);

    LCD_Send4Bits(0x02);

    delay_ms(5);

    LCD_Command(0x28);

    LCD_Command(0x0C);

    LCD_Command(0x06);

    LCD_Command(0x01);

    delay_ms(5);
}

/************* PRINT STRING *************/

void LCD_String(char *str)
{
    while(*str)
    {
        LCD_Data(*str++);

    }
}

/************* CURSOR *************/

void LCD_SetCursor(uint8_t row,
                   uint8_t col)
{
    uint8_t address;

    if(row == 0)
    {
        address = 0x80 + col;
    }
    else
    {
        address = 0xC0 + col;
    }

    LCD_Command(address);
}

