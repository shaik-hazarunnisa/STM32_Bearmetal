/*
 * stm32l476_uart_drivers.h
 *
 *  Created on: May 12, 2026
 *      Author: Admin
 */

#ifndef INC_STM32L476_UART_DRIVERS_H_
#define INC_STM32L476_UART_DRIVERS_H_

#include "stm32l476xx.h"
/******************************************************************
 * USART CONFIGURATION STRUCTURE
 ******************************************************************/
typedef struct
{
    uint8_t  USART_Mode;
    uint32_t USART_Baud;
    uint8_t  USART_NoOfStopBits;
    uint8_t  USART_WordLength;
    uint8_t  USART_ParityControl;
    uint8_t  USART_HWFlowControl;

}USART_Config_t;


/******************************************************************
 * USART HANDLE STRUCTURE
 ******************************************************************/
typedef struct
{
    USART_RegDef_t *pUSARTx;
    USART_Config_t USART_Config;

    uint8_t  *pTxBuffer;
    uint8_t  *pRxBuffer;

    uint32_t TxLen;
    uint32_t RxLen;

    uint8_t  TxBusyState;
    uint8_t  RxBusyState;

}USART_Handle_t;

void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_RegDef_t *pUSARTx);

/*
 * Data Send and Receive
 */
void USART_SendData(USART_RegDef_t *pUSARTx,uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_RegDef_t *pUSARTx, uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void USART_IRQHandler(USART_Handle_t *pHandle);

/*
 * Other Peripheral Control APIs
 */
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi);
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint32_t FlagName);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);


void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv);

#endif /* INC_STM32L476_UART_DRIVERS_H_*/
