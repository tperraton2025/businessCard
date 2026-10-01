#include <main.h>

#include <gpio.h>
#include <spi.h>

int32_t HD_SPI_Transmit_DMA(const uint8_t *pu8_data, size_t u32_size);
int32_t HD_SPI_TxCpltCallback(void);