/*
 * stm32l476xx_spi_drivers.h
 *
 *  Created on: May 7, 2026
 *      Author: Admin
 */

#ifndef INC_STM32L476XX_SPI_DRIVERS_H_
#define INC_STM32L476XX_SPI_DRIVERS_H_

#include "stm32l476xx.h"

typedef struct {
	uint8_t DeviceMode;   // Master/Slave
	uint8_t BusConfig;    // Full duplex
	uint8_t SclkSpeed;    // Baud rate
	uint8_t DFF;          // Data frame format
	uint8_t CPOL;
	uint8_t CPHA;
	uint8_t SSM;
} SPI_Config_t;

typedef struct {
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPI_Config;
} SPI_Handle_t;


#define SPI_DEVICE_MODE_MASTER        1
#define SPI_DEVICE_MODE_SLAVE         0


/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD             1
#define SPI_BUS_CONFIG_HD             2
#define SPI_BUS_CONFIG_SIMPLEX_TXONLY 3
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY 4

#define SPI_SCLK_SPEED_DIV2      0
#define SPI_SCLK_SPEED_DIV4      1
#define SPI_SCLK_SPEED_DIV8      2
#define SPI_SCLK_SPEED_DIV16     3
#define SPI_SCLK_SPEED_DIV32     4
#define SPI_SCLK_SPEED_DIV64     5
#define SPI_SCLK_SPEED_DIV128    6
#define SPI_SCLK_SPEED_DIV256    7


/*
 * @SPI_DFF
 */
//#define SPI_DFF_8BITS            0
//#define SPI_DFF_16BITS           1

#define SPI_CPOL_HIGH      1
#define SPI_CPOL_LOW       0

/*
 * @CPHA
 */
#define SPI_CPHA_HIGH      1
#define SPI_CPHA_LOW       0

/*
 * @SPI_SSM
 */
#define SPI_SSM_EN         1
#define SPI_SSM_DI         0

#define SPI_DFF_8BITS     7
#define SPI_DFF_16BITS    15

#define SPI_TXP_FLAG   (1 << 1)
#define SPI_RXP_FLAG   (1 << 0)
#define SPI_BUSY_FLAG    (1 << SPI_SR_BSY)

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);
uint8_t SPI_Transfer(SPI_RegDef_t *pSPIx, uint8_t data);



/*
 * Data Send and Receive
*/
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

uint8_t SPI_TxRx(SPI_RegDef_t *pSPIx, uint8_t data);
/*
* IRQ Configuration and ISR handling
*/
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
void W25Q_ReadData(SPI_Handle_t *pSPIHandle, uint32_t addr,
                   uint8_t *buffer,
                   uint16_t len);
void W25Q_WriteData(SPI_Handle_t *pSPIHandle,
                    uint32_t addr,
                    uint8_t *data,
                    uint16_t len);
void W25Q_WaitBusy(SPI_Handle_t *pSPIHandle);
uint8_t W25Q_ReadStatus(SPI_Handle_t *pSPIHandle);
void W25Q_WriteEnable(SPI_Handle_t *pSPIHandle);
uint32_t W25Q_ReadID(SPI_Handle_t *pSPIHandle);  */

#endif /* INC_STM32L476XX_SPI_DRIVERS_H_ */
