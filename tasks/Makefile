# C sources
C_SOURCES += \
tasks/taskSys.c \
tasks/inter/inter.c \
tasks/inter/logger.c \

# C includes
C_INCLUDES +=  	\
-Itasks/Inc 	\

ifdef ENABLE_I2S
include tasks/i2s/Makefile
endif

ifdef ENABLE_FLASH
include tasks/flash/Makefile
include tasks/logger/Makefile
endif

ifdef ENABLE_MP3
include tasks/mp3/Makefile
endif

ifdef ENABLE_IMU
include tasks/imu/Makefile
endif

ifdef ENABLE_GUI
include tasks/gui/Makefile
endif