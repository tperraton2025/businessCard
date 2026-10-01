
TARGET = BusinessCard
FAMILY = stm32g4

######################################
# source
######################################
ASM_SOURCES =  		\
startup_stm32g491xx.s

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
-DSTM32G491xx

#######################################
# LDFLAGS
#######################################
# link script
LDSCRIPT = STM32G491XX_FLASH.ld
