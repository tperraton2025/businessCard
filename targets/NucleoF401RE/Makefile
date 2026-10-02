TARGET = BusinessCard
FAMILY = stm32f4

######################################
# source
######################################
ASM_SOURCES =  															\
lib/CMSIS/Device/ST/STM32F4xx/Source/Templates/gcc/startup_stm32f401xe.s

#######################################
# CFLAGS
#######################################
# cpu
CPU = -mcpu=cortex-m4

# fpu
FPU = -mfpu=fpv4-sp-d16

# float-abi
FLOAT-ABI = -mfloat-abi=hard

# mcu
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

# C defines
C_DEFS =  \
-DSTM32F401xE

#######################################
# LDFLAGS
#######################################
# link script
LDSCRIPT = STM32F401XX_FLASH.ld


