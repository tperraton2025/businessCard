TARGET = business_card
FAMILY = stm32g4 

######################################
# source
###################################### 

ASM_SOURCES =  		\
lib/CMSIS/Device/ST/STM32G4xx/Source/Templates/gcc/startup_stm32g491xx.s 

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

ENABLE_IMU = true
ENABLE_I2S = true
ENABLE_MP3 = true
ENABLE_FLASH = true

# C defines
C_DEFS =  		\
-DSTM32G491xx

#######################################
# LDFLAGS
#######################################
# link script
LDSCRIPT = STM32G491XX_FLASH.ld
