#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476xx_spi_drivers.h"
#include <string.h>

/*
 * SPI1 Pins
 * PA4  -> NSS
 * PA5  -> SCLK
 * PA6  -> MISO
 * PA7  -> MOSI
 */

#define Flash_CMD_WRITE_ENABLE      0x06
#define Flash_CMD_WRITE_DISABLE     0x04
#define Flash_CMD_READ_STATUS1      0x05
#define Flash_CMD_PAGE_PROGRAM      0x02
#define Flash_CMD_READ_DATA         0x03
#define Flash_CMD_FAST_READ         0x0B
#define Flash_CMD_SECTOR_ERASE      0x20
#define Flash_CMD_CHIP_ERASE        0xC7
#define Flash_CMD_JEDEC_ID          0x9F



#define Flash_CS_PORT               GPIOA
#define Flash_CS_PIN                4


SPI_Handle_t SPI1Handle;
#define FLASH_CS_ENABLE() \
        GPIO_WriteToOutputPin(Flash_CS_PORT, Flash_CS_PIN, GPIO_PIN_RESET)

#define FLASH_CS_DISABLE() \
        GPIO_WriteToOutputPin(Flash_CS_PORT, Flash_CS_PIN, GPIO_PIN_SET)
 unsigned char buffer[50];
 void Flash_PageWrite(uint32_t addr, uint8_t *buf, uint16_t len);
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
    SPIPins.pGPIOx = GPIOA;

    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = 4;

    GPIO_Init(&SPIPins);

 /*   GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_SET);


    GPIO_Handle_t GPIO_LED;

    GPIO_LED.pGPIOx = GPIOB;

    GPIO_LED.GPIO_PinConfig.GPIO_PinNumber = 5;
    GPIO_LED.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GPIO_LED.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GPIO_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_LED.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&GPIO_LED);
    GPIO_WriteToOutputPin(GPIOB,6,GPIO_PIN_SET); */
}
/*************
void SPI_FLASH_Init(void) {
	GPIO_Handle_t spiPins;
	GPIO_Handle_t spics;
	GPIO_Handle_t spiMosi;
	GPIO_Handle_t spiMiso;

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
	spiMiso.pGPIOx = GPIOA;
	// MISO
	spiMiso.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	spiMiso.GPIO_PinConfig.GPIO_PinNumber = 6;
	spiPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	spiMiso.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	spiMiso.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	spiMiso.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_Init(&spiMiso);

	spiMosi.pGPIOx = GPIOA;
	// MOSI
	spiMosi.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	spiMosi.GPIO_PinConfig.GPIO_PinNumber = 7;
	spiPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	spiMosi.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	spiMosi.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	spiMosi.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&spiMosi);

	spics.pGPIOx = GPIOA;
	// CS (manual)
	spics.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	spics.GPIO_PinConfig.GPIO_PinNumber = 4;
	spics.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	spics.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	spics.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_Init(&spics);

	GPIO_WriteToOutputPin(GPIOA, 4, 1); // CS HIGH
}************/
void Flash_CS_LOW(void) {
	GPIO_WriteToOutputPin(Flash_CS_PORT, Flash_CS_PIN, 0);
}

void Flash_CS_HIGH(void) {
	GPIO_WriteToOutputPin(Flash_CS_PORT, Flash_CS_PIN, 1);
}

void Flash_Init(void) {
	Flash_CS_HIGH();
}
void Flash_ReadID(uint8_t *id) {
	uint8_t cmd = Flash_CMD_JEDEC_ID;

	Flash_CS_LOW();

	SPI_SendData(SPI1, &cmd, 1);

	SPI_ReceiveData(SPI1, id, 3);

	Flash_CS_HIGH();
}
void Flash_WriteEnable(void)
{
	uint8_t cmd = Flash_CMD_WRITE_ENABLE;

	Flash_CS_LOW();

		SPI_SendData(SPI1, &cmd, 1);

        Flash_CS_HIGH();
}
uint8_t Flash_ReadStatus(void)
{
	uint8_t cmd = Flash_CMD_READ_STATUS1;
		uint8_t status;

		Flash_CS_LOW();

		SPI_SendData(SPI1, &cmd, 1);

		SPI_ReceiveData(SPI1, &status, 1);

		Flash_CS_HIGH();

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

	    while(len > 0)
	    {
	        uint16_t chunk;

	        chunk = 256 - (addr % 256);

	        if(chunk > len)
	            chunk = len;

	        Flash_PageWrite(addr, data, chunk);

	        addr += chunk;
	        data  += chunk;
	        len  -= chunk;
	    }
}
void Flash_Read(uint32_t addr,
                uint8_t *buffer,
                uint16_t len)
{
	uint8_t cmd[4];

		cmd[0] = Flash_CMD_READ_DATA;
		cmd[1] = (addr >> 16) & 0xFF;
		cmd[2] = (addr >> 8) & 0xFF;
		cmd[3] = addr & 0xFF;

		Flash_CS_LOW();

		SPI_SendData(SPI1, cmd, 4);

		SPI_ReceiveData(SPI1, buffer, len);

		Flash_CS_HIGH();
}

void Flash_EraseSector(uint32_t addr) {
	Flash_WriteEnable();

	uint8_t cmd[4];

	cmd[0] = Flash_CMD_SECTOR_ERASE;
	cmd[1] = (addr >> 16) & 0xFF;
	cmd[2] = (addr >> 8) & 0xFF;
	cmd[3] = addr & 0xFF;

	Flash_CS_LOW();

	SPI_SendData(SPI1, cmd, 4);

	Flash_CS_HIGH();

	Flash_WaitBusy();
}

void Flash_PageWrite(uint32_t addr, uint8_t *buf, uint16_t len) {
	Flash_WriteEnable();

	uint8_t cmd[4];

	cmd[0] = Flash_CMD_PAGE_PROGRAM;
	cmd[1] = (addr >> 16) & 0xFF;
	cmd[2] = (addr >> 8) & 0xFF;
	cmd[3] = addr & 0xFF;

	Flash_CS_LOW();

	SPI_SendData(SPI1, cmd, 4);

	SPI_SendData(SPI1, buf, len);

	Flash_CS_HIGH();

	Flash_WaitBusy();
}

int main(void)
{
    uint8_t txData[] = "HELLO";
    uint8_t rxData[10] = {0};
    GPIOA_CLK_EN();

    SPI_PeriClockControl(SPI1, ENABLE);

    SPI_Inits();
    SPI1_GPIOInits();
    SPI_PeriClockControl(SPI1, ENABLE);
    Flash_Write(0x000000, txData, 5);

    Flash_Read(0x000000, rxData, 5);

    while(1)
    {

    }
}
