#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476_uart_drivers.h"
#include "stm32l476xx_i2c_drivers.h"
#include <stdio.h>
#include <string.h>

USART_Handle_t USARTHandle;


void TIM2_Init(void)
{
    RCC->APB1ENR1 |= (1 << 0);

    TIM2->PSC = 79;
    TIM2->ARR = 0xFFFFFFFF;

    TIM2->CNT = 0;

    TIM2->CR1 |= (1 << 0);
}

void TIM2_InputCapture_Init(void)
{
    /******** Enable clocks ********/
    RCC->AHB2ENR |= (1 << 1);      // GPIOB
    RCC->APB1ENR1 |= (1 << 0);     // TIM2

    /******** PB3 -> TIM2_CH2 ********/
    GPIOB->MODER &= ~(3 << (3 * 2));
    GPIOB->MODER |=  (2 << (3 * 2));

    GPIOB->AFR[0] &= ~(1 << (3 * 4));
    GPIOB->AFR[0] |= (1 << (3 * 4));

    /******** TIM2 config ********/
    TIM2->PSC = 79;          // 1 MHz timer
    TIM2->ARR = 0xFFFFFFFF;

    /******** CH2 input capture ********/
    TIM2->CCMR1 &= ~(3 << 8);
    TIM2->CCMR1 |=  (1 << 8);

    /******** Capture rising edge ********/
    TIM2->CCER &= ~(1 << 5);

    /******** Enable capture ********/
    TIM2->CCER |= (1 << 4);

    /******** Enable counter ********/
    TIM2->CR1 |= (1 << 0);
}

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

void delay_us(uint32_t us)
{
    TIM2->CNT = 0;

    while(TIM2->CNT < us);
}

void GPIO_Init_Custom(void)
{
    /* Enable GPIOB clock */
    RCC->AHB2ENR |= (1 << 1);

    /******** PB6 -> OUTPUT (TRIG) ********/
    GPIOB->MODER &= ~(3 << (6 * 2));
    GPIOB->MODER |=  (1 << (6 * 2));

    /******** PB7 -> INPUT (ECHO) ********/
    GPIOB->MODER &= ~(3 << (3 * 2));

    /******** PB7 PULL DOWN ********/
    GPIOB->PUPDR &= ~(3 << (3 * 2));
    GPIOB->PUPDR |=  (2 << (3 * 2));
}
void Trigger_Ultrasonic(void)
{
    /* LOW */
    GPIOB->ODR &= ~(1 << 6);

    delay_us(2);

    /* HIGH for 10 us */
    GPIOB->ODR |= (1 << 6);

    delay_us(10);
    GPIOB->ODR &= ~(1 << 6);
}

uint32_t Measure_Time(void)
{
    /* Wait for echo HIGH */
    TIM2->CNT = 0;

    while(!(GPIOB->IDR & (1 << 7)))
    {
        if(TIM2->CNT > 30000)
            return 0;
    }

    /* Start timing */
    TIM2->CNT = 0;

    /* Wait for echo LOW */
    while(GPIOB->IDR & (1 << 7))
    {
        if(TIM2->CNT > 30000)
            return 0;
    }

    return TIM2->CNT;
}

uint32_t Get_Distance(void)
{
    uint32_t rising = 0;
    uint32_t falling = 0;
    uint32_t pulse_width = 0;

    Trigger_Ultrasonic();

    /******** Wait Rising Edge ********/
    while(!(TIM2->SR & (1 << 2)));

    rising = TIM2->CCR2;

    TIM2->SR &= ~(1 << 2);

    /******** Falling Edge ********/
    TIM2->CCER |= (1 << 5);

    while(!(TIM2->SR & (1 << 2)));

    falling = TIM2->CCR2;

    TIM2->SR &= ~(1 << 2);

    /******** Back to Rising Edge ********/
    TIM2->CCER &= ~(1 << 5);

    /******** Pulse Width ********/
    if(falling > rising)
    {
        pulse_width = falling - rising;
    }
    else
    {
        pulse_width =
            (0xFFFFFFFF - rising) + falling;
    }

    return (pulse_width * 343) / 20000;
}

int main(void)
{
	uint32_t distance;
	 char msg[50];
	UART_GPIO_Init();

	    UART_Init();
	    USART_PeriClockControl(USART2, ENABLE);
	    USART_PeripheralControl(USART2, ENABLE);
    GPIO_Init_Custom();
    TIM2_Init();
    TIM2_InputCapture_Init();

    while(1)
    {
        distance = Get_Distance();

        snprintf(msg,
                 sizeof(msg),
                 "Distance1 = %ld cm\r\n",
                 distance);

        USART_SendData(USART2,
                       (uint8_t*)msg,
                       strlen(msg));

        delay_us(6000000);
    }
}
