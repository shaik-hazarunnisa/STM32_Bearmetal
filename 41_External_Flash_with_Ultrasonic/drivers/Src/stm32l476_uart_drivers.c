/*
 * stm32l476_uart_drives.c
 *
 *  Created on: May 12, 2026
 *      Author: Admin
 */

#include "stm32l476_uart_drivers.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476xx.h"



 /******************************************************************
  * @fn          - USART_SetBaudRate
  *
  * @brief       - Configures baud rate register (BRR)
  *
  * @param[in]   - pUSARTx : USART peripheral base address
  * @param[in]   - BaudRate : desired baud rate
  *
  * @return      - none
  *
  * @Note        - For STM32L476 (oversampling by 16)
  ******************************************************************/

uint32_t RCC_GetPCLK1Value(void)
{
    return 16000000;
}

uint32_t RCC_GetPCLK2Value(void)
{
    return 16000000;
}

void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
    uint32_t PCLK;
    uint32_t usartdiv;

    if(pUSARTx == USART1)
    {
        PCLK = RCC_GetPCLK2Value();
    }
    else
    {
        PCLK = RCC_GetPCLK1Value();
    }

    usartdiv = (PCLK + (BaudRate/2U)) / BaudRate;

    pUSARTx->BRR = 34;
}
/******************************************************************
 * USART Peripheral Clock Setup
 ******************************************************************/
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(pUSARTx == USART1)
        {
            USART1_PCLK_EN();
        }
        else if(pUSARTx == USART2)
        {
            USART2_PCLK_EN();
        }
        else if(pUSARTx == USART3)
        {
            USART3_PCLK_EN();
        }
        else if(pUSARTx == UART4)
        {
            UART4_PCLK_EN();
        }
        else if(pUSARTx == UART5)
        {
            UART5_PCLK_EN();
        }
    }
    else
    {
        if(pUSARTx == USART1)
        {
            USART1_PCLK_DI();
        }
        else if(pUSARTx == USART2)
        {
            USART2_PCLK_DI();
        }
        else if(pUSARTx == USART3)
        {
            USART3_PCLK_DI();
        }
        else if(pUSARTx == UART4)
        {
            UART4_PCLK_DI();
        }
        else if(pUSARTx == UART5)
        {
            UART5_PCLK_DI();
        }
    }
}

/******************************************************************
 * USART Init
 ******************************************************************/
void USART_Init(USART_Handle_t *pUSARTHandle)
{
    uint32_t tempreg = 0;

    /************ Enable Clock ************/
    USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

    /************ Configure Word Length ************/
    tempreg |= pUSARTHandle->USART_Config.USART_WordLength;

    /************ Configure Stop Bits ************/
    tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP_Pos;

    /************ Configure Parity ************/
    tempreg |= pUSARTHandle->USART_Config.USART_ParityControl;

    /************ Configure Mode ************/
    tempreg |= pUSARTHandle->USART_Config.USART_Mode;

    pUSARTHandle->pUSARTx->CR1 = tempreg;

    /************ Configure Baudrate ************/
    USART_SetBaudRate(pUSARTHandle->pUSARTx,
                      pUSARTHandle->USART_Config.USART_Baud);

    /************ Enable USART ************/
    pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_UE_Pos);
}

/******************************************************************
 * USART DeInit
 ******************************************************************/
void USART_DeInit(USART_RegDef_t *pUSARTx)
{
    if(pUSARTx == USART1)
    {
        USART1_REG_RESET();
    }
    else if(pUSARTx == USART2)
    {
        USART2_REG_RESET();
    }
    else if(pUSARTx == USART3)
    {
        USART3_REG_RESET();
    }
    else if(pUSARTx == UART4)
    {
        UART4_REG_RESET();
    }
    else if(pUSARTx == UART5)
    {
        UART5_REG_RESET();
    }
}

/******************************************************************
 * Send Data
 ******************************************************************/
void USART_SendData(USART_RegDef_t *pUSARTx,
                    uint8_t *pTxBuffer,
                    uint32_t Len)
{
    for(uint32_t i = 0; i < Len; i++)
    {
        while(!USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE));

        pUSARTx->TDR = (*pTxBuffer & (uint8_t)0xFF);

        pTxBuffer++;
    }

    while(!USART_GetFlagStatus(pUSARTx, USART_FLAG_TC));
}

/******************************************************************
 * Receive Data
 ******************************************************************/
void USART_ReceiveData(USART_RegDef_t *pUSARTx,
                       uint8_t *pRxBuffer,
                       uint32_t Len)
{
    for(uint32_t i = 0; i < Len; i++)
    {
        while(!USART_GetFlagStatus(pUSARTx, USART_FLAG_RXNE));

        *pRxBuffer = (uint8_t)(pUSARTx->RDR & 0xFF);

        pRxBuffer++;
    }
}

/******************************************************************
 * Send Data Interrupt Mode
 ******************************************************************/
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,
                         uint8_t *pTxBuffer,
                         uint32_t Len)
{
    uint8_t txstate = pUSARTHandle->TxBusyState;

    if(txstate != USART_BUSY_IN_TX)
    {
        pUSARTHandle->TxLen = Len;
        pUSARTHandle->pTxBuffer = pTxBuffer;
        pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;
        if(pUSARTHandle->TxLen == 0)
        {
        	pUSARTHandle->pUSARTx->CR1 &=
                    ~(1 << USART_CR1_TXEIE_Pos);
        }
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TXEIE_Pos);

        return txstate;
    }

    return USART_BUSY_IN_TX;
}

/******************************************************************
 * Receive Data Interrupt Mode
 ******************************************************************/
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,
                            uint8_t *pRxBuffer,
                            uint32_t Len)
{
    uint8_t rxstate = pUSARTHandle->RxBusyState;

    if(rxstate != USART_BUSY_IN_RX)
    {
        pUSARTHandle->RxLen = Len;
        pUSARTHandle->pRxBuffer = pRxBuffer;
        pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;

        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_RXNEIE_Pos);

        return rxstate;
    }

    return USART_BUSY_IN_RX;
}

/******************************************************************
 * IRQ Interrupt Config
 ******************************************************************/
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(IRQNumber <= 31)
        {
            NVIC_ISER0 |= (1 << IRQNumber);
        }
        else if(IRQNumber < 64)
        {
            NVIC_ISER1 |= (1 << (IRQNumber % 32));
        }
        else if(IRQNumber < 96)
        {
            NVIC_ISER2 |= (1 << (IRQNumber % 32));
        }
        else
        {
            NVIC_ISER3 |= (1 << (IRQNumber % 32));
        }
    }
}
/******************************************************************
 * IRQ Priority Config
 ******************************************************************/
void USART_IRQPriorityConfig(uint8_t IRQNumber,
                             uint32_t IRQPriority)
{
	 uint8_t iprx = IRQNumber / 4;
	    uint8_t iprx_section = IRQNumber % 4;

	    uint8_t shift_amount =
	        (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

	    *(NVIC_PR_BASE_ADDR + iprx) |=
	        (IRQPriority << shift_amount);
}

/******************************************************************
 * USART IRQ Handler
 ******************************************************************/
void USART_IRQHandler(USART_Handle_t *pHandle)
{
    uint32_t temp1, temp2;

    /******** TXE ********/
    temp1 = pHandle->pUSARTx->ISR & USART_FLAG_TXE;
    temp2 = pHandle->pUSARTx->CR1 & (1 << USART_CR1_TXEIE_Pos);

    if(temp1 && temp2)
    {
        if(pHandle->TxLen > 0)
        {
            pHandle->pUSARTx->TDR = *(pHandle->pTxBuffer);

            pHandle->pTxBuffer++;
            pHandle->TxLen--;
        }

        if(pHandle->TxLen == 0)
        {
            pHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TXEIE_Pos);

            pHandle->TxBusyState = USART_READY;

            USART_ApplicationEventCallback(pHandle,
                                           USART_EVENT_TX_CMPLT);
        }
    }

    /******** RXNE ********/
    temp1 = pHandle->pUSARTx->ISR & USART_FLAG_RXNE;
    temp2 = pHandle->pUSARTx->CR1 & (1 << USART_CR1_RXNEIE_Pos);

    if(temp1 && temp2)
    {
        *(pHandle->pRxBuffer) =
            (uint8_t)(pHandle->pUSARTx->RDR & 0xFF);

        pHandle->pRxBuffer++;
        pHandle->RxLen--;

        if(pHandle->RxLen == 0)
        {
            pHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_RXNEIE_Pos);

            pHandle->RxBusyState = USART_READY;

            USART_ApplicationEventCallback(pHandle,
                                           USART_EVENT_RX_CMPLT);
        }
    }
}

/******************************************************************
 * Peripheral Control
 ******************************************************************/
void USART_PeripheralControl(USART_RegDef_t *pUSARTx,
                             uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        pUSARTx->CR1 |= (1 << USART_CR1_UE_Pos);
    }
    else
    {
        pUSARTx->CR1 &= ~(1 << USART_CR1_UE_Pos);
    }
}

/******************************************************************
 * Get Flag Status
 ******************************************************************/
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx,
                            uint32_t FlagName)
{
    if(pUSARTx->ISR & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}

/******************************************************************
 * Clear Flag
 ******************************************************************/
void USART_ClearFlag(USART_RegDef_t *pUSARTx,
                     uint16_t StatusFlagName)
{
    pUSARTx->ICR |= StatusFlagName;
}

/*
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,
                                    uint8_t AppEv)
{
    if(AppEv == USART_EVENT_TX_CMPLT)
    {
        GPIO_ToggleOutputPin(GPIOA, 5);
    }
    else if(AppEv == USART_EVENT_RX_CMPLT)
    {
        GPIO_ToggleOutputPin(GPIOA, 6);
    }
}
*/

