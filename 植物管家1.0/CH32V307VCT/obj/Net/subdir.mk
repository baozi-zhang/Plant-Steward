################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Net/MqttKit.c \
../Net/cJSON.c \
../Net/esp8266.c \
../Net/onenet.c 

C_DEPS += \
./Net/MqttKit.d \
./Net/cJSON.d \
./Net/esp8266.d \
./Net/onenet.d 

OBJS += \
./Net/MqttKit.o \
./Net/cJSON.o \
./Net/esp8266.o \
./Net/onenet.o 

DIR_OBJS += \
./Net/*.o \

DIR_DEPS += \
./Net/*.d \

DIR_EXPANDS += \
./Net/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
Net/%.o: ../Net/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Debug" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Core" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/User" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Peripheral/inc" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Hardware" -I"c:/Users/47117/Desktop/大三下保研资料/CH32V307VCT/CH32V307VCT/Net" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

