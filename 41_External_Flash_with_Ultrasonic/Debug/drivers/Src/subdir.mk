################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/Src/stm32l476_uart_drivers.c \
../drivers/Src/stm32l476xx_gpio_drivers.c \
../drivers/Src/stm32l476xx_i2c_drivers.c \
../drivers/Src/stm32l476xx_spi.c 

OBJS += \
./drivers/Src/stm32l476_uart_drivers.o \
./drivers/Src/stm32l476xx_gpio_drivers.o \
./drivers/Src/stm32l476xx_i2c_drivers.o \
./drivers/Src/stm32l476xx_spi.o 

C_DEPS += \
./drivers/Src/stm32l476_uart_drivers.d \
./drivers/Src/stm32l476xx_gpio_drivers.d \
./drivers/Src/stm32l476xx_i2c_drivers.d \
./drivers/Src/stm32l476xx_spi.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/Src/%.o drivers/Src/%.su drivers/Src/%.cyclo: ../drivers/Src/%.c drivers/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32L4 -DSTM32 -DNUCLEO_L476RG -DSTM32L476RGTx -c -I../Inc -I"C:/Users/Admin/Documents/STM32_W_Bearmetal/41_External_Flash_with_Ultrasonic/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-drivers-2f-Src

clean-drivers-2f-Src:
	-$(RM) ./drivers/Src/stm32l476_uart_drivers.cyclo ./drivers/Src/stm32l476_uart_drivers.d ./drivers/Src/stm32l476_uart_drivers.o ./drivers/Src/stm32l476_uart_drivers.su ./drivers/Src/stm32l476xx_gpio_drivers.cyclo ./drivers/Src/stm32l476xx_gpio_drivers.d ./drivers/Src/stm32l476xx_gpio_drivers.o ./drivers/Src/stm32l476xx_gpio_drivers.su ./drivers/Src/stm32l476xx_i2c_drivers.cyclo ./drivers/Src/stm32l476xx_i2c_drivers.d ./drivers/Src/stm32l476xx_i2c_drivers.o ./drivers/Src/stm32l476xx_i2c_drivers.su ./drivers/Src/stm32l476xx_spi.cyclo ./drivers/Src/stm32l476xx_spi.d ./drivers/Src/stm32l476xx_spi.o ./drivers/Src/stm32l476xx_spi.su

.PHONY: clean-drivers-2f-Src

