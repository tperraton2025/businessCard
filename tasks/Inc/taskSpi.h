#ifndef TASK_SPI_H
#define TASK_SPI_H
#include <FreeRTOS.h>
#include <cmsis_os.h>

typedef struct spiDmaRequest
{
    const void *data;
    size_t len;
    TaskHandle_t task;
} spiDmaRequest_t;

typedef spiDmaRequest_t *spiDmaRequest_h;

void spiTask_Init(void);
void spiTaskDestroy(void);

spiDmaRequest_h spiDmaRequest(void);

BaseType_t iSendSpiRequest(const uint8_t *data, size_t len);

#endif