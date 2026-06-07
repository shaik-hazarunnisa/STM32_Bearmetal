################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/SD_card.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/w25qxx.c 

OBJS += \
./Src/SD_card.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/w25qxx.o 

C_DEPS += \
./Src/SD_card.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/w25qxx.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32L4 -DSTM32 -DNUCLEO_L476RG -DSTM32L476RGTx -c -I../Inc -I"C:/Users/Admin/Documents/STM32_W_Bearmetal/41_External_Flash_with_Ultrasonic/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/SD_card.cyclo ./Src/SD_card.d ./Src/SD_card.o ./Src/SD_card.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/w25qxx.cyclo ./Src/w25qxx.d ./Src/w25qxx.o ./Src/w25qxx.su

.PHONY: clean-Src

