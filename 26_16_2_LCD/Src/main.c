#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476_uart_drivers.h"
#include <string.h>
#include "LCD.h"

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

int main()
{
	/*GPIO_PeriClockControl(GPIOA, ENABLE);
    UART_GPIO_Init();

    UART_Init();
    USART_PeriClockControl(USART2, ENABLE);
    USART_PeripheralControl(USART2, ENABLE);
    char TxBuffer[20] = "Hello From UART\r\n";
    char RxBuffer[20] = "\0";
    int len = strlen(TxBuffer);

    while(1)
    {
    	 USART_SendData(USART2 ,(uint8_t*)TxBuffer,len);
    	// USART_ReceiveData(USART2,(uint8_t*)RxBuffer,len);
    	 delay_ms(100);
    }*/

	//LCD_Command(0x01);
	 LCD_Init();
	 LCD_String("H ");
	 while(1)
	 	    {
		// LCD_Command(0x01);
	    LCD_SetCursor(0,0);

	    LCD_String("STM32L476RG");

	    LCD_SetCursor(1,0);

	    LCD_String("16x2 LCD");
	    delay_ms(500);



	    }
}
