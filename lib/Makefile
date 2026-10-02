# C sources
C_SOURCES +=					\
lib/files/rodata_files.c 		\
lib/core/sBuf.c 				\
lib/core/sTime.c				\
lib/core/core_assert.c 			\
lib/FATFS/App/app_fatfs.c 		\
lib/FATFS/Target/user_diskio.c 

# C includes
C_INCLUDES +=  							\
-Ilib 									\
-Ilib/CMSIS/Device/ST/STM32G4xx/Include \
-Ilib/CMSIS/Include 					\
-Ilib/23AA02M 							\
-Ilib/lis3mdl 							\
-Ilib/files 							\
-Ilib/core 								\
-Ilib 									\
-Ilib/FATFS/Target 						\
-Ilib/FATFS/App

include lib/gui/Makefile
include lib/Fonts/Makefile
include lib/hal/Makefile 
include lib/hd/Makefile 
include lib/USB_Device/Makefile 

 