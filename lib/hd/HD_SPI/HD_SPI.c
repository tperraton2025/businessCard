#define SPI_DEVICES_CNT (1)

#include <HD_GPIO.h>
#include <HD_SPI.h>
#include <core_assert.h>
#include <core_util.h>
typedef struct sSpiDev
{
  psSPi spi;
  pcsGpioDef cs;
  int32_t (*tx_callback)(void);
  int32_t (*rx_callback)(void);
} sSpiDev;

static sSpiDev sSpiDevArr[SPI_DEVICES_CNT];
static uint32_t u32_spiDevCnt;

void HD_SPI_Init(const char *const name)
{
  struct sSpi *dev = MX_SPI_ByName(name);
  assert(dev);
  return MX_SPI_Init(dev);
}

int32_t HD_SPI_Transmit_DMA(sSpiDev *pDev,
                            const uint8_t *pu8_data,
                            size_t u32_size,
                            int32_t (*callback)(void))
{
  pDev->tx_callback = callback;
  return MX_SPI_Transmit_DMA(pDev->spi,
                             pu8_data,
                             u32_size);
}

void MX_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
  for (size_t ii = 0;
       ii < ARRAY_DIM(sSpiDevArr);
       ii++)
  {
    if (sSpiDevArr[ii].tx_callback)
    {
      sSpiDevArr[ii].tx_callback();
      break;
    }
  }

}

sSpiDev *HD_SPI_Device(const char *const pcSpiName,
                       const char *const pcGpioName)
{
  assert(ARRAY_DIM(sSpiDevArr) > u32_spiDevCnt);
  sSpiDev *dev = &sSpiDevArr[u32_spiDevCnt];

  dev->spi = MX_SPI_ByName(pcSpiName);
  dev->cs = HD_Gpio_ByName(pcGpioName);

  assert(dev->spi);
  assert(dev->cs);

  u32_spiDevCnt++;

  return dev;
}

int32_t HD_SPI_Select(sSpiDev *pDev)
{
  assert(pDev);
  return HD_Gpio_Set(pDev->cs, 0);
}

int32_t HD_SPI_UnSelect(sSpiDev *pDev)
{
  assert(pDev);
  uint16_t wait = UINT16_MAX;
  while (wait && (MX_SPI_Busy(pDev->spi)))
  {
    wait--;
  }
  return HD_Gpio_Set(pDev->cs, 1);
}
