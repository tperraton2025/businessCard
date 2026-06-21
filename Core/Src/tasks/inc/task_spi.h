#ifndef TASK_SPI_H
#define TASK_SPI_H

typedef struct spiDmaRequest
{
    const void *data;
    size_t len;
    TaskHandle_t task;
} spiDmaRequest_t;

typedef spiDmaRequest_t *spiDmaRequest_h;

void spiTaskInit(void);
void spiTaskDestroy(void);

spiDmaRequest_h spiDmaRequest(void);
void spi1SendDmaRequest(const uint8_t *data, size_t len);

#endif