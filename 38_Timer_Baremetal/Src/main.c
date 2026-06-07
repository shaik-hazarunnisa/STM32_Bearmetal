#include "stm32l476xx.h"

volatile uint8_t flag = 0;

/************* LED INIT *************/
void LED_Init(void)
{
    /* Enable GPIOA clock */
    RCC->AHB2ENR |= (1 << 0);

    /* PA5 output mode */
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));

    /* Push pull */
    GPIOA->OTYPER &= ~(1 << 5);

    /* High speed */
    GPIOA->OSPEEDR |= (3 << (5 * 2));

    /* No pull-up/down */
    GPIOA->PUPDR &= ~(3 << (5 * 2));
}

/************* TIMER2 INIT *************/
void TIM2_Init(void)
{
    /* Enable TIM2 clock */
    RCC->APB1ENR1 |= (1 << 0);

    /*
     * Timer clock = 16 MHz
     *
     * Prescaler = 16000 - 1
     * Timer frequency:
     *
     * 16000000 / 16000 = 1000 Hz
     *
     * 1 count = 1 ms
     */

    TIM2->PSC = 16000 - 1;

    /*
     * Auto reload value
     *
     * 500 counts = 500 ms
     */

    TIM2->ARR = 500 - 1;

    /* Clear counter */
    TIM2->CNT = 0;

    /* Enable update interrupt */
    TIM2->DIER |= (1 << 0);

    /* Enable TIM2 interrupt in NVIC */
    NVIC_ISER0 |= (1 << TIM2_IRQn);

    /* Start timer */
    TIM2->CR1 |= (1 << 0);
}

/************* TIMER2 ISR *************/
void TIM2_IRQHandler(void)
{
    /* Check update interrupt flag */
    if(TIM2->SR & (1 << 0))
    {
        /* Clear UIF flag */
        TIM2->SR &= ~(1 << 0);

        flag = 1;
    }
}

/************* MAIN *************/
int main(void)
{
    LED_Init();

    TIM2_Init();

    while(1)
    {
        if(flag)
        {
            flag = 0;

            GPIOA->ODR ^= (1 << 5);
        }
    }
}
