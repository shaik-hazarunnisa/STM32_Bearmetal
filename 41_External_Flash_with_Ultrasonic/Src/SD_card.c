/*
 * SD_card.c
 *
 *  Created on: May 28, 2026
 *      Author: Admin
 */

/**************** SPI TRANSFER ****************/

#include "stm32l476xx.h"
#include "stm32l476xx_spi.h"
#include "stm32l476xx_gpio_drivers.h"
#include "SD_card.h"

/**************** DUMMY CLOCKS ****************/


#define SD_CS_LOW()   GPIO_WriteToOutputPin(GPIOA,4,0)
#define SD_CS_HIGH()  GPIO_WriteToOutputPin(GPIOA,4,1)



uint8_t SPI1_Transfer(uint8_t data)
{
    while(!(SPI1->SR & (1 << 1)));

    *((volatile uint8_t*)&SPI1->DR) = data;

    while(!(SPI1->SR & (1 << 0)));

    return *((volatile uint8_t*)&SPI1->DR);
}

void SD_SendClock(void)
{
    for(int i=0;i<10;i++)
    {
        SPI1_Transfer(0xFF);
    }
}

/**************** SD COMMAND ****************/
uint8_t SD_SendCommand(uint8_t cmd,
                       uint32_t arg,
                       uint8_t crc)
{
    uint8_t response;

    SPI1_Transfer(cmd | 0x40);

    SPI1_Transfer(arg >> 24);

    SPI1_Transfer(arg >> 16);

    SPI1_Transfer(arg >> 8);

    SPI1_Transfer(arg);

    SPI1_Transfer(crc);

    for(int i=0;i<100;i++)
    {
        response = SPI1_Transfer(0xFF);

        if(response != 0xFF)
        {
            return response;
        }
    }

    return 0xFF;
}
/**************** SD INIT ****************/
uint8_t SD_Init(void)
{
    SD_CS_HIGH();

    SD_SendClock();

    SD_CS_LOW();

    if(SD_SendCommand(0,0,0x95) == 0x01)
    {
        SD_CS_HIGH();

        SPI1_Transfer(0xFF);

        return 1;
    }

    SD_CS_HIGH();

    SPI1_Transfer(0xFF);

    return 0;
}

/**************** WRITE BLOCK ****************/

uint8_t SD_WriteSingleBlock(uint32_t block,
                            uint8_t *data)
{
    uint8_t response;

    SD_CS_LOW();

    response =
    SD_SendCommand(24,block * 512,0xFF);

    if(response != 0x00)
    {
        SD_CS_HIGH();

        return 0;
    }

    SPI1_Transfer(0xFE);

    for(int i=0;i<512;i++)
    {
        SPI1_Transfer(data[i]);
    }

    SPI1_Transfer(0xFF);

    SPI1_Transfer(0xFF);

    response = SPI1_Transfer(0xFF);

    if((response & 0x1F) != 0x05)
    {
        SD_CS_HIGH();

        return 0;
    }

    while(SPI1_Transfer(0xFF) == 0);

    SD_CS_HIGH();

    SPI1_Transfer(0xFF);

    return 1;
}

/**************** READ BLOCK ****************/

uint8_t SD_ReadSingleBlock(uint32_t block,
                           uint8_t *data)
{
    uint8_t token;

    SD_CS_LOW();

    if(SD_SendCommand(17,
                      block * 512,
                      0xFF) != 0x00)
    {
        SD_CS_HIGH();

        return 0;
    }

    while((token = SPI1_Transfer(0xFF))
            == 0xFF);

    if(token != 0xFE)
    {
        SD_CS_HIGH();

        return 0;
    }

    for(int i=0;i<512;i++)
    {
        data[i] = SPI1_Transfer(0xFF);
    }

    SPI1_Transfer(0xFF);

    SPI1_Transfer(0xFF);

    SD_CS_HIGH();

    SPI1_Transfer(0xFF);

    return 1;
}



