#include "stm32l476xx.h"

#include "stm32l476xx_gpio_drivers.h"

void delay(void)
{
	for(uint32_t i=0;i<50000 ; i++);
}
int main(void)
{
	GPIO_Handle_t GpioLed;
	GPIO_Handle_t GpioBtn;

	GpioLed.pGPIOx = GPIOA;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber =5;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOA,ENABLE);
	GPIO_Init(&GpioLed);

	 GpioBtn.pGPIOx = GPIOC;
	 GpioBtn.GPIO_PinConfig.GPIO_PinNumber =13;
	 GpioBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
	 GpioBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	 GpioBtn.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	 GpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
		GPIO_PeriClockControl(GPIOC,ENABLE);
		GPIO_Init(&GpioBtn);

		GPIO_IRQPriorityConfig(40,15);
		GPIO_IRQConfig(40,15,ENABLE);


	while(1)
	{
	//	GPIO_ToggleOutputPin(GPIOA,5);
//		delay();
	}
}

void EXTI15_10_IRQHandler(void)
{
	GPIO_IRQHandling(13);
	GPIO_ToggleOutputPin(GPIOA,5);
}
