#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476xx_spi.h"
#include <string.h>

/*
 * SPI1 Pins
 * PA4  -> NSS
 * PA5  -> SCLK
 * PA6  -> MISO
 * PA7  -> MOSI
 */

SPI_Handle_t SPI1Handle;
#define FLASH_CS_ENABLE()      GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_RESET)
#define FLASH_CS_DISABLE()     GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_SET)

 unsigned char buffer[50];

 void SPI_Inits(void)
 {
 	SPI1Handle.pSPIx = SPI1;

 	SPI1Handle.SPI_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
 	SPI1Handle.SPI_Config.BusConfig  = SPI_BUS_CONFIG_FD;
 	SPI1Handle.SPI_Config.SclkSpeed  = SPI_SCLK_SPEED_DIV16;
 	SPI1Handle.SPI_Config.DFF        = SPI_DFF_8BITS;
 	SPI1Handle.SPI_Config.CPOL       = SPI_CPOL_LOW;
 	SPI1Handle.SPI_Config.CPHA       = SPI_CPHA_LOW;
 	SPI1Handle.SPI_Config.SSM        = SPI_SSM_EN;

 	SPI_Init(&SPI1Handle);
 }
/**
void SPI1_GPIOInits(void)
{
	GPIOA_CLK_EN();
	GPIOB_CLK_EN();
    GPIO_Handle_t SPIPins;

    SPIPins.pGPIOx = GPIOA;

    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
    SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    //SCLK
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = 5;
    GPIO_Init(&SPIPins);

    //MISO
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = 6;
    GPIO_Init(&SPIPins);

    //MOSI
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = 7;
    GPIO_Init(&SPIPins);

    //CS -> GPIO Output
    SPIPins.pGPIOx = GPIOB;

    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = 6;

    GPIO_Init(&SPIPins);

    GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_SET);


    GPIO_Handle_t GPIO_LED;

    GPIO_LED.pGPIOx = GPIOB;

    GPIO_LED.GPIO_PinConfig.GPIO_PinNumber = 5;
    GPIO_LED.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GPIO_LED.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GPIO_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&GPIO_LED);
    GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_SET);
}***/

void SPI_FLASH_Init(void) {
	GPIO_Handle_t spiPins;

	memset(&spiPins, 0, sizeof(spiPins));

	spiPins.pGPIOx = GPIOA;

	spiPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	spiPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5; // AF5 (SPI1)
	spiPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	spiPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	spiPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	// SCK
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 5;
	GPIO_Init(&spiPins);

	// MISO
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 6;
	GPIO_Init(&spiPins);

	// MOSI
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 7;
	GPIO_Init(&spiPins);

	// CS (manual)
	spiPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 4;
	GPIO_Init(&spiPins);

	GPIO_WriteToOutputPin(GPIOA, 4, 1); // CS HIGH
}

void Flash_WriteEnable(void)
{
    uint8_t cmd = 0x06;

    FLASH_CS_ENABLE();

    SPI_SendData(SPI1, &cmd, 1);

    FLASH_CS_DISABLE();
}
uint8_t Flash_ReadStatus(void)
{
    uint8_t cmd = 0x05;
    uint8_t status;

    FLASH_CS_ENABLE();

    SPI_SendData(SPI1, &cmd, 1);

    SPI_ReceiveData(SPI1, &status, 1);

    FLASH_CS_DISABLE();

    return status;
}
void Flash_WaitBusy(void)
{
    while(Flash_ReadStatus() & 0x01);
}

void Flash_Write(uint32_t addr,
                 uint8_t *data,
                 uint16_t len)
{
    uint8_t header[4];

    Flash_WriteEnable();

    FLASH_CS_ENABLE();

    header[0] = 0x02; // Page program
    header[1] = (addr >> 16) & 0xFF;
    header[2] = (addr >> 8) & 0xFF;
    header[3] = addr & 0xFF;

    SPI_SendData(SPI1, header, 4);

    SPI_SendData(SPI1, data, len);

    FLASH_CS_DISABLE();

    Flash_WaitBusy();
}
void Flash_Read(uint32_t addr,
                uint8_t *buffer,
                uint16_t len)
{
    uint8_t header[4];

    FLASH_CS_ENABLE();

    header[0] = 0x03; // Read command
    header[1] = (addr >> 16) & 0xFF;
    header[2] = (addr >> 8) & 0xFF;
    header[3] = addr & 0xFF;

    SPI_SendData(SPI1, header, 4);

    SPI_ReceiveData(SPI1, buffer, len);

    FLASH_CS_DISABLE();
}
int main(void)
{
    uint8_t txData[] = "HELLO";
    uint8_t rxData[10] = {0};


    SPI_PeriClockControl(SPI1, ENABLE);

    SPI_Inits();
    SPI_FLASH_Init();

    Flash_Write(0x000000, txData, 5);

    Flash_Read(0x000000, rxData, 5);

    while(1)
    {

    }
}
