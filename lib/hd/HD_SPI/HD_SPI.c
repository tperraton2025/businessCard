#include <HD_SPI.h>

int32_t HD_SPI_Transmit_DMA(const uint8_t *pu8_data, size_t u32_size)
{
  return MX_SPI_Transmit_DMA(pu8_data, u32_size);
}

void MX_SPI_TxCpltCallback(void)
{
  HD_SPI_TxCpltCallback();
}