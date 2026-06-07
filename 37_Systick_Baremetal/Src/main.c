#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"

volatile uint32_t g_msTicks = 0;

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

    /* No pull-up pull-down */
    GPIOA->PUPDR &= ~(3 << (5 * 2));
}



/************* SYSTICK INIT *************/
void SysTick_Init(void)
{
    /*
     * 16 MHz clock
     * 1 ms tick:
     *
     * 16000000 / 1000 = 16000
     */

    SysTick->LOAD = 16000 - 1;

    /* Clear current value */
    SysTick->VAL = 0;

    /*
     * CTRL bits:
     * Bit 0 -> ENABLE
     * Bit 1 -> TICKINT
     * Bit 2 -> CLKSOURCE
     */

    SysTick->CTRL =
            (1 << 0) |   // ENABLE
            (1 << 1) |   // INTERRUPT ENABLE
            (1 << 2);    // PROCESSOR CLOCK
}
/************* SYSTICK HANDLER *************/
void SysTick_Handler(void)
{
    g_msTicks++;
}

void Delay_Ms(uint32_t delay)
{
    uint32_t start = g_msTicks;

    while((g_msTicks - start) < delay);
}

/************* MAIN *************/
int main(void)
{
    LED_Init();

    SysTick_Init();

    while(1)
    {
        GPIOA->ODR ^= (1 << 5);

        Delay_Ms(500);
    }
}
