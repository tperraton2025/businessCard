#include <main.h>

#include <gpio.h>
#include <spi.h>
typedef struct sSpiDev *psSpiDev;

void HD_SPI_Init(const char *const name);

psSpiDev HD_SPI_Device(const char *const pcSpiName,
                       const char *const pcGpioName);

int32_t HD_SPI_Transmit_DMA(psSpiDev pDev, const uint8_t *, size_t);
int32_t HD_SPI_TxCpltCallback(void);

int32_t HD_SPI_Select(psSpiDev pDev);
int32_t HD_SPI_UnSelect(psSpiDev pDev);