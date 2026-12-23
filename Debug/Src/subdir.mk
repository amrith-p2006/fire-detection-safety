################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/adc_sensors.c \
../Src/dht11.c \
../Src/fire_logic.c \
../Src/gpio_alarm.c \
../Src/lcd_i2c.c \
../Src/main.c \
../Src/ssd1306.c \
../Src/stm32f1xx_hal_msp.c \
../Src/stm32f1xx_it.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/system_stm32f1xx.c \
../Src/uart_gps.c \
../Src/uart_gsm.c 

OBJS += \
./Src/adc_sensors.o \
./Src/dht11.o \
./Src/fire_logic.o \
./Src/gpio_alarm.o \
./Src/lcd_i2c.o \
./Src/main.o \
./Src/ssd1306.o \
./Src/stm32f1xx_hal_msp.o \
./Src/stm32f1xx_it.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/system_stm32f1xx.o \
./Src/uart_gps.o \
./Src/uart_gsm.o 

C_DEPS += \
./Src/adc_sensors.d \
./Src/dht11.d \
./Src/fire_logic.d \
./Src/gpio_alarm.d \
./Src/lcd_i2c.d \
./Src/main.d \
./Src/ssd1306.d \
./Src/stm32f1xx_hal_msp.d \
./Src/stm32f1xx_it.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/system_stm32f1xx.d \
./Src/uart_gps.d \
./Src/uart_gsm.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/adc_sensors.cyclo ./Src/adc_sensors.d ./Src/adc_sensors.o ./Src/adc_sensors.su ./Src/dht11.cyclo ./Src/dht11.d ./Src/dht11.o ./Src/dht11.su ./Src/fire_logic.cyclo ./Src/fire_logic.d ./Src/fire_logic.o ./Src/fire_logic.su ./Src/gpio_alarm.cyclo ./Src/gpio_alarm.d ./Src/gpio_alarm.o ./Src/gpio_alarm.su ./Src/lcd_i2c.cyclo ./Src/lcd_i2c.d ./Src/lcd_i2c.o ./Src/lcd_i2c.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/ssd1306.cyclo ./Src/ssd1306.d ./Src/ssd1306.o ./Src/ssd1306.su ./Src/stm32f1xx_hal_msp.cyclo ./Src/stm32f1xx_hal_msp.d ./Src/stm32f1xx_hal_msp.o ./Src/stm32f1xx_hal_msp.su ./Src/stm32f1xx_it.cyclo ./Src/stm32f1xx_it.d ./Src/stm32f1xx_it.o ./Src/stm32f1xx_it.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/system_stm32f1xx.cyclo ./Src/system_stm32f1xx.d ./Src/system_stm32f1xx.o ./Src/system_stm32f1xx.su ./Src/uart_gps.cyclo ./Src/uart_gps.d ./Src/uart_gps.o ./Src/uart_gps.su ./Src/uart_gsm.cyclo ./Src/uart_gsm.d ./Src/uart_gsm.o ./Src/uart_gsm.su

.PHONY: clean-Src

