################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Hardware/JW01.c \
../Hardware/OLED.c \
../Hardware/adcx.c \
../Hardware/bh1750.c \
../Hardware/body_hw.c \
../Hardware/dht11.c \
../Hardware/duoji.c \
../Hardware/pump.c \
../Hardware/rain.c \
../Hardware/sys.c \
../Hardware/touch.c \
../Hardware/usart.c \
../Hardware/waterhigh.c \
../Hardware/zhuodu.c 

C_DEPS += \
./Hardware/JW01.d \
./Hardware/OLED.d \
./Hardware/adcx.d \
./Hardware/bh1750.d \
./Hardware/body_hw.d \
./Hardware/dht11.d \
./Hardware/duoji.d \
./Hardware/pump.d \
./Hardware/rain.d \
./Hardware/sys.d \
./Hardware/touch.d \
./Hardware/usart.d \
./Hardware/waterhigh.d \
./Hardware/zhuodu.d 

OBJS += \
./Hardware/JW01.o \
./Hardware/OLED.o \
./Hardware/adcx.o \
./Hardware/bh1750.o \
./Hardware/body_hw.o \
./Hardware/dht11.o \
./Hardware/duoji.o \
./Hardware/pump.o \
./Hardware/rain.o \
./Hardware/sys.o \
./Hardware/touch.o \
./Hardware/usart.o \
./Hardware/waterhigh.o \
./Hardware/zhuodu.o 

DIR_OBJS += \
./Hardware/*.o \

DIR_DEPS += \
./Hardware/*.d \

DIR_EXPANDS += \
./Hardware/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
Hardware/%.o: ../Hardware/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Debug" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Core" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/User" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Peripheral/inc" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Hardware" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Net" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

