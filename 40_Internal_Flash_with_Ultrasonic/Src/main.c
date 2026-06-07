#include "stm32l476xx.h"
#include "stm32l476xx_gpio_drivers.h"
#include "stm32l476_uart_drivers.h"
#include "stm32l476xx_spi.h"
#include <stdio.h>
#include <string.h>

USART_Handle_t USARTHandle;
SPI_Handle_t SPI1Handle;

#define FLASH_USER_START_ADDR   0x0803F800
void SPI1_inits(void);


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

    TIM2->SR = 0;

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

void SPI_GPIO_Init(void) {
	GPIO_Handle_t spiPins;

	memset(&spiPins, 0, sizeof(spiPins));

	spiPins.pGPIOx = GPIOA;

	spiPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	spiPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5; // AF5 (SPI1)
	spiPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	spiPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	spiPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	// SCK
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 5;
	GPIO_Init(&spiPins);

	// MISO
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 6;
	GPIO_Init(&spiPins);

	// MOSI
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 7;
	GPIO_Init(&spiPins);

	// CS (manual)
	spiPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	spiPins.GPIO_PinConfig.GPIO_PinNumber = 4;
	GPIO_Init(&spiPins);

	GPIO_WriteToOutputPin(GPIOA, 4, 1); // CS HIGH
	SPI1_inits();
}


void SPI1_inits(void)
{
SPI1Handle.pSPIx = SPI1;

	SPI1Handle.SPI_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI1Handle.SPI_Config.BusConfig = SPI_BUS_CONFIG_FD;
	SPI1Handle.SPI_Config.SclkSpeed = SPI_SCLK_SPEED_DIV16;
	SPI1Handle.SPI_Config.DFF = SPI_DFF_8BITS;
	SPI1Handle.SPI_Config.CPOL = SPI_CPOL_LOW;
	SPI1Handle.SPI_Config.CPHA = SPI_CPHA_LOW;
	SPI1Handle.SPI_Config.SSM = SPI_SSM_EN;

	SPI_Init(&SPI1Handle);
}

void Flash_Unlock(void)
{
    if(FLASH_CR & (1 << 31))
    {
        FLASH_KEYR = FLASH_KEY1;

        FLASH_KEYR = FLASH_KEY2;
    }
}

void Flash_Lock(void)
{
    FLASH_CR |= (1 << 31);
}


void Flash_ClearErrors(void)
{
    FLASH_SR |= (1 << 3); // PROGERR
    FLASH_SR |= (1 << 4); // WRPERR
    FLASH_SR |= (1 << 5); // PGAERR
    FLASH_SR |= (1 << 6); // SIZERR
    FLASH_SR |= (1 << 7); // PGSERR
}

void Flash_Erase_Page(uint32_t page)
{
    while(FLASH_SR & (1 << 16));

    Flash_ClearErrors();

    FLASH_CR |= (1 << 1);

    FLASH_CR &= ~(0xFF << 3);

    FLASH_CR |= (page << 3);

    FLASH_CR &= ~(1 << 11);

    FLASH_CR |= (1 << 16);

    while(FLASH_SR & (1 << 16));

    FLASH_CR &= ~(1 << 1);
}

void Flash_Write(uint32_t address,
                 uint64_t data)
{
    while(FLASH_SR & (1 << 16));

    Flash_ClearErrors();

    FLASH_CR |= (1 << 0);

    *(volatile uint32_t*)address =
            (uint32_t)data;

    *(volatile uint32_t*)(address + 4) =
            (uint32_t)(data >> 32);

    while(FLASH_SR & (1 << 16));

    FLASH_CR &= ~(1 << 0);
}

uint64_t Flash_Read(uint32_t address)
{
    return *(volatile uint64_t*)address;
}

int main(void)
{
	uint32_t distance;
	 char msg[50];
	 char buff[50]={0};
	// uint32_t len;
	 GPIO_PeriClockControl(GPIOA, ENABLE);
	 GPIO_PeriClockControl(GPIOB, ENABLE);
	UART_GPIO_Init();

	    UART_Init();
	    USART_PeriClockControl(USART2, ENABLE);
	    USART_PeripheralControl(USART2, ENABLE);
    GPIO_Init_Custom();
    TIM2_Init();
    TIM2_InputCapture_Init();
    Flash_Unlock();

    Flash_Erase_Page(127);

    Flash_Lock();


    while(1)
    {
        distance = Get_Distance();
        memset(msg,0,sizeof(msg));

        snprintf(msg,
                 sizeof(msg),
                 "Distance1 = %lu cm\r\n",
                 (unsigned long)distance);

        USART_SendData(USART2,
                       (uint8_t*)msg,
                       strlen(msg));

        uint64_t flashData;

        Flash_Unlock();

       flashData =  (uint64_t)distance;
       Flash_Erase_Page(127);

        Flash_Write(FLASH_USER_START_ADDR,
                    flashData);

        Flash_Lock();

        flashData = Flash_Read(FLASH_USER_START_ADDR);

        snprintf(buff,
                 sizeof(buff),
                 "Distance2 = %lu cm\r\n",
                 (unsigned long)((uint32_t)flashData));
        USART_SendData(USART2,
                       (uint8_t*)buff,
                       strlen(buff));

        for(volatile int i=0;i<1000000;i++);

    }
}
