/*
 * stm32l476xx_spi_drivers.c
 *
 *  Created on: May 7, 2026
 *      Author: Admin
 */

#include "stm32l476xx.h"
#include "stm32l476xx_spi_drivers.h"

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
    if(pSPIx->SR & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(pSPIx == SPI1)
        {
            SPI1_CLK_ENABLE();
        }
        else if(pSPIx == SPI2)
        {
            SPI2_CLK_ENABLE();
        }
        else if(pSPIx == SPI3)
        {
            SPI3_CLK_ENABLE();
        }
    }
    else
    {
    	if(pSPIx == SPI1)
    	        {
    	            SPI1_CLK_DISABLE();
    	        }
    	        else if(pSPIx == SPI2)
    	        {
    	            SPI2_CLK_DISABLE();
    	        }
    	        else if(pSPIx == SPI3)
    	        {
    	            SPI3_CLK_DISABLE();
    	        }
    }
}
void SPI_Init(SPI_Handle_t *pSPIHandle) {
	uint32_t temp = 0;

	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	/* -------- Device Mode -------- */
	temp |= (pSPIHandle->SPI_Config.DeviceMode << SPI_CR1_MSTR);

	/* -------- Bus Config -------- */
	if (pSPIHandle->SPI_Config.BusConfig == SPI_BUS_CONFIG_FD) {
		temp &= ~(1 << SPI_CR1_BIDIMODE);   // full
	} else if (pSPIHandle->SPI_Config.BusConfig == SPI_BUS_CONFIG_HD) {
		temp |= (1 << SPI_CR1_BIDIMODE);    // half
	} else if (pSPIHandle->SPI_Config.BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY) {
		temp &= ~(1 << SPI_CR1_BIDIMODE);   // 2-line
		temp |= (1 << SPI_CR1_RXONLY);     // RX only
	}

	/* -------- Baud Rate -------- */
	temp |= (pSPIHandle->SPI_Config.SclkSpeed << SPI_CR1_BR);

	/* -------- CPOL & CPHA -------- */
	temp |= (pSPIHandle->SPI_Config.CPOL << SPI_CR1_CPOL);
	temp |= (pSPIHandle->SPI_Config.CPHA << SPI_CR1_CPHA);

	/* -------- DFF -------- */
	/* -------- Data size (CR2 DS bits) -------- */
	pSPIHandle->pSPIx->CR2 &= ~(0xF << SPI_CR2_DS);

	if (pSPIHandle->SPI_Config.DFF == SPI_DFF_8BITS)
		pSPIHandle->pSPIx->CR2 |= (7 << SPI_CR2_DS);   // 8-bit
	else
		pSPIHandle->pSPIx->CR2 |= (15 << SPI_CR2_DS);  // 16-bit

	/* -------- SSM -------- */
	temp |= (pSPIHandle->SPI_Config.SSM << SPI_CR1_SSM);

	pSPIHandle->pSPIx->CR1 = temp;

	/* -------- SSI (must for master + SSM) -------- */
	if (pSPIHandle->SPI_Config.SSM == SPI_SSM_EN) {
		pSPIHandle->pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	}

	/* -------- Enable SPI -------- */
	pSPIHandle->pSPIx->CR1 |= (1 << SPI_CR1_SPE);
}

/* ================= SEND ================= */
/**************
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len) {
	while (Len > 0) {

		while (!(pSPIx->SR & SPI_TXE_FLAG))
			;

		if (pSPIx->CR1 & (1 << SPI_CR1_CRCL))
				{

			pSPIx->DR = *((uint16_t*) pTxBuffer);

			Len -= 2;
			pTxBuffer += 2;
		} else
		{
			pSPIx->DR = *pTxBuffer;

			Len--;
			pTxBuffer++;
		}
	}


	while (pSPIx->SR & SPI_BUSY_FLAG)
		;
}
uint8_t SPI_TxRx(SPI_RegDef_t *pSPIx, uint8_t data)
{
    uint8_t rxdata;

    while(!(pSPIx->SR & (1 << 1)));

    *((__vo uint8_t*)&pSPIx->TXDR) = data;

    pSPIx->CR1 |= (1 << 9);

    while(!(pSPIx->SR & (1 << 0)));

    rxdata = *((__vo uint8_t*)&pSPIx->RXDR);

    return rxdata;
}***/
void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
    if(pSPIx == SPI1)
    {
        SPI1_REG_RESET();
    }
    else if(pSPIx == SPI2)
    {
        SPI2_REG_RESET();
    }
    else if(pSPIx == SPI3)
    {
        SPI3_REG_RESET();
    }
}


void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len) {
	while (Len > 0) {
		/* Wait until TXE = 1 */
		while (!(pSPIx->SR &SPI_TXP_FLAG));

		/* Check DFF */
		if (pSPIx->CR1 & (1 << SPI_CR1_CRCL))   // 16-bit mode
				{
			/* Load 16-bit data */
			pSPIx->DR = *((uint16_t*) pTxBuffer);

			Len -= 2;
			pTxBuffer += 2;
		} else   // 8-bit mode
		{
			pSPIx->DR = *pTxBuffer;

			Len--;
			pTxBuffer++;
		}
	}

	/* Wait until SPI not busy */
	while (pSPIx->SR & SPI_BUSY_FLAG)
		;
}

/* ================= RECEIVE ================= */

void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len) {
	while (Len > 0) {
		/* Wait until TXE = 1 */
		while (!(pSPIx->SR & SPI_TXP_FLAG))
			;

		/* Check DFF */
		if (pSPIx->CR1 & (1 << SPI_CR1_CRCL))   // 16-bit mode
				{
			pSPIx->DR = 0xFFFF;   // send dummy 16-bit

			while (!(pSPIx->SR &  SPI_RXP_FLAG))
				;

			*((uint16_t*) pRxBuffer) = pSPIx->DR;

			pRxBuffer += 2;
			Len -= 2;
		} else   // 8-bit mode
		{
			*((volatile uint8_t*) &pSPIx->DR) = 0xFF;   // dummy byte

			while (!(pSPIx->SR & SPI_RXP_FLAG));

			*pRxBuffer = pSPIx->DR;

			pRxBuffer++;
			Len--;
		}
	}

	/* Wait until SPI not busy */
	while (pSPIx->SR & SPI_BUSY_FLAG)
		;
}

uint8_t SPI_Transfer(SPI_RegDef_t *pSPIx, uint8_t data)
{
	while (!(pSPIx->SR & SPI_TXP_FLAG))
		;
	pSPIx->DR = data;

	while (!(pSPIx->SR & SPI_TXP_FLAG));
	return pSPIx->DR;
}
/********************
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t IRQPriority, uint8_t En_or_Dis) {
	if (En_or_Dis) {
		if (IRQNumber <= 31)
			NVIC_ISER0 |= (1 << IRQNumber);
		else if (IRQNumber < 64)
			NVIC_ISER1 |= (1 << (IRQNumber % 32));
		else if (IRQNumber < 96)
			NVIC_ISER2 |= (1 << (IRQNumber % 32));
	} else {
		if (IRQNumber <= 31)
			NVIC_ICER0 |= (1 << IRQNumber);
		else if (IRQNumber < 64)
			NVIC_ICER1 |= (1 << (IRQNumber % 32));
		else if (IRQNumber < 96)
			NVIC_ICER2 |= (1 << (IRQNumber % 32));
	}

	uint8_t iprx = IRQNumber / 4;
	uint8_t section = IRQNumber % 4;

	NVIC_IPR[iprx] &= ~(0xFF << (8 * section));
	NVIC_IPR[iprx] |= (IRQPriority << (8 * section));
}

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority) {
	uint8_t iprx = IRQNumber / 4;
	uint8_t section = IRQNumber % 4;

	uint8_t shift = (8 * section) + 4;

	NVIC_IPR[iprx] &= ~(0xF << shift);
	NVIC_IPR[iprx] |= (IRQPriority << shift);
}

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority) {
	uint8_t iprx = IRQNumber / 4;
	uint8_t section = IRQNumber % 4;

	uint8_t shift = (8 * section) + 4;

	NVIC_IPR[iprx] &= ~(0xF << shift);
	NVIC_IPR[iprx] |= (IRQPriority << shift);
}

void SPI_IRQHandling(SPI_Handle_t *pHandle) {
	uint8_t temp1, temp2;


	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

	if (temp1 && temp2) {
		// transmit next byte
		// SPI_TXE_InterruptHandle(pHandle);
	}


	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

	if (temp1 && temp2) {
		// receive data
		// SPI_RXNE_InterruptHandle(pHandle);
	}

	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

	if (temp1 && temp2) {
		// clear OVR
		volatile uint8_t temp;
		temp = pHandle->pSPIx->DR;
		temp = pHandle->pSPIx->SR;
		(void) temp;
	}
}
***************************************************/
