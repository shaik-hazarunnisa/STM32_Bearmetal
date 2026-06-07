#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476_uart_drivers.h"
#include "stm32l476xx_i2c_drivers.h"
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

#include "stm32l476xx.h"

volatile uint32_t adc_value = 0;

/************************************************
 * ADC1 INIT
 ***********************************************/
void ADC1_Init(void)
{
    /******** GPIOA CLOCK ********/
    RCC->AHB2ENR |= (1 << 0);

    /******** PA0 ANALOG ********/
    GPIOA->MODER |= (3 << 0);

    GPIOA->PUPDR &= ~(3 << 0);

    /******** ADC CLOCK ENABLE ********/
    RCC->AHB2ENR |= (1 << 13);

    /******** ADC CLOCK SOURCE ********/
    RCC->CCIPR &= ~(3 << 28);
    RCC->CCIPR |=  (1 << 28);
    ADC123_COMMON->CCR &= ~(3 << 16);

    /******** EXIT DEEP POWER DOWN ********/
    ADC1->CR &= ~(1 << 29);

    /******** ENABLE ADC REGULATOR ********/
    ADC1->CR |= (1 << 28);

    /******** WAIT ********/
    for(volatile int i = 0; i < 10000; i++);

    /******** ENSURE ADC DISABLED ********/
    if(ADC1->CR & (1 << 0))
    {
        ADC1->CR |= (1 << 1);

        while(ADC1->CR & (1 << 0));
    }

    /******** START CALIBRATION ********/
    ADC1->CR |= (1 << 31);

    /******** WAIT CALIBRATION ********/
    while(ADC1->CR & (1 << 31));

    /******** CLEAR READY FLAG ********/
    ADC1->ISR |= (1 << 0);

    /******** ENABLE ADC ********/
    ADC1->CR |= (1 << 0);

    /******** WAIT READY ********/
    while(!(ADC1->ISR & (1 << 0)));

    /******** CHANNEL 5 ********/
    ADC1->SQR1 &= ~(0x1F << 6);
    ADC1->SQR1 |=  (5 << 6);

    /******** SEQUENCE LENGTH = 1 ********/
    ADC1->SQR1 &= ~(0xF << 0);

    /******** SAMPLE TIME ********/
    ADC1->SMPR1 |= (7 << 15);
}
uint32_t ADC_Read(void)
{
    /******** START CONVERSION ********/
    ADC1->CR |= (1 << 2);

    /******** WAIT FOR EOC ********/
    while(!(ADC1->ISR & (1 << 2)));

    /******** RETURN ADC VALUE ********/
    return ADC1->DR;
}


int main(void)
{
    ADC1_Init();

    while(1)
    {
        adc_value = ADC_Read();
    }
}
/************* ADC READ *************/
//uint32_t ADC_Read(void)
//{
//    /******** Start Conversion ********/
//    ADC1->CR |= (1 << 2);
//
//    /******** Wait End Of Conversion ********/
//    while(!(ADC1->ISR & (1 << 2)));
//
//    /******** Return Result ********/
//    return ADC1->DR;
//}
/************* MAIN *************/
//int main(void)
//{
//    ADC1_Init();
//
//    while(1)
//    {
//        adc_value = ADC_Read();
//    }
//}
