#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476_uart_drivers.h"
#include <string.h>

USART_Handle_t USARTHandle;




void UART_GPIO_Init()
{
    GPIO_Handle_t UARTPins;

    UARTPins.pGPIOx = GPIOA;

    UARTPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    UARTPins.GPIO_PinConfig.GPIO_PinAltFunMode = 7;
    UARTPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    UARTPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    UARTPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    /************ USART1_TX -> PA9 ************/
    UARTPins.GPIO_PinConfig.GPIO_PinNumber = 2;
    GPIO_Init(&UARTPins);

    /************ USART1_RX -> PA10 ************/
    UARTPins.GPIO_PinConfig.GPIO_PinNumber = 3;
    GPIO_Init(&UARTPins);
}

void LED_Init()
{
    GPIO_Handle_t GpioLed;

    GPIO_PeriClockControl(GPIOA, ENABLE);

    GpioLed.pGPIOx = GPIOA;

    GpioLed.GPIO_PinConfig.GPIO_PinNumber = 5;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&GpioLed);
}
void UART_Init()
{
    USARTHandle.pUSARTx = USART2;

    USARTHandle.USART_Config.USART_Mode = USART_MODE_TXRX;

    USARTHandle.USART_Config.USART_Baud = USART_STD_BAUD_115200;

    USARTHandle.USART_Config.USART_NoOfStopBits = 1;

    USARTHandle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;

    USARTHandle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;

    USARTHandle.USART_Config.USART_HWFlowControl = 0;

    USART_Init(&USARTHandle);
}

void USART2_IRQHandler(void)
{
	USART_IRQHandler(&USARTHandle);
}

void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,
                                    uint8_t AppEv)
{
    if(AppEv == USART_EVENT_TX_CMPLT)
    {
        /* Transmission completed */
    	 char msg[] = "ISR Executed\r\n";

    	        USART_SendData(USART2,
    	                       (uint8_t*)msg,
    	                       strlen(msg));
        GPIO_ToggleOutputPin(GPIOA,5);
    }
}

int main()
{
	GPIO_PeriClockControl(GPIOA, ENABLE);
    UART_GPIO_Init();
    LED_Init();

    UART_Init();
    USART_PeriClockControl(USART2, ENABLE);
    USART_PeripheralControl(USART2, ENABLE);
    char TxBuffer[20] = "Hello From UART\r\n";
    char RxBuffer[20] = "\0";
    int len = strlen(TxBuffer);

    USART_IRQInterruptConfig(USART2_IRQn,ENABLE);
    USART_IRQPriorityConfig(USART2_IRQn,15);
    while(1)
    {
    	USART_SendDataIT(&USARTHandle ,
    	                 (uint8_t*)TxBuffer,
    	                 len);
    	// USART_ReceiveData(USART2,(uint8_t*)RxBuffer,len);
    	 delay_ms(100);
    }
}
