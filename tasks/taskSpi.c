#include <main.h>
#include <helper.h>
#include <core_assert.h>

#include <taskSpi.h>
#include <taskSys.h>

#include <gpio.h>
#include <spi.h>
#include <stm32g4xx_hal_spi.h> 

#include <string.h>

extern SPI_HandleTypeDef hspi1;
osThreadId spiTaskHandle;

typedef struct spiTaskRunner
{
    osMessageQId sysCmdQueue;
    osMessageQId psSpiQueue;

} spiTaskRunner_t;

typedef spiTaskRunner_t *spiTaskRunner_h;

static spiTaskRunner_h spiRunner = NULL;

static void startSpiTask(void const *argument);
unsigned int spi1TransmitDma(unsigned char *data, size_t size);

void spiTask_Init(void)
{
    osThreadDef(spiTask, startSpiTask, osPriorityRealtime, 0, 128);
    spiTaskHandle = osThreadCreate(osThread(spiTask), NULL);
}

void spiTaskDestroy(void)
{
    if (spiRunner)
    {
        if (spiRunner->sysCmdQueue)
        {
            osMessageDelete(spiRunner->sysCmdQueue);
        }
        if (spiRunner->psSpiQueue)
        {
            osMessageDelete(spiRunner->psSpiQueue);
        }
        free(spiRunner);
    }
}

static void startSpiTask(void const *argument)
{
    unsigned int txDelay = 0;
    unsigned short sysCmd = 0;

    spiDmaRequest_t spiCmd = {0};

    assert(!spiRunner);
    spiRunner = pvPortMalloc(sizeof(spiTaskRunner_t));
    assert(spiRunner);
    memset(spiRunner, 0, sizeof(spiTaskRunner_t));

    osMessageQDef_t queueDef = {0};
    queueDef.queue_sz = 8;
    queueDef.item_sz = sizeof(spiDmaRequest_t);
    spiRunner->psSpiQueue = osMessageCreate(&queueDef, NULL);
    assert(spiRunner->psSpiQueue);

    queueDef.queue_sz = 4;
    queueDef.item_sz = sizeof(unsigned short);
    spiRunner->sysCmdQueue = osMessageCreate(&queueDef, NULL);
    assert(spiRunner->sysCmdQueue);

    for (;;)
    {
        xQueueReceive(spiRunner->psSpiQueue, &spiCmd, HAL_MAX_DELAY);
        xQueueReceive(spiRunner->sysCmdQueue, &sysCmd, (TickType_t)0U);

        if (spiCmd.task)
        {
            txDelay = spi1TransmitDma((unsigned char *)spiCmd.data, spiCmd.len);
            xTaskNotifyGive(spiCmd.task);
            spiCmd.task = 0;
            assert(txDelay < UINT32_MAX);
        }
    }
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(spiTaskHandle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

spiDmaRequest_h spiDmaRequest(void)
{
    spiDmaRequest_h req = pvPortMalloc(sizeof(spiDmaRequest_t));
    memset(req, 0, sizeof(spiDmaRequest_t));
    return req;
}

BaseType_t iSendSpiRequest(const unsigned char *data, size_t len)
{
    spiDmaRequest_t req = {.data = data, .len = len};

    req.task = xTaskGetCurrentTaskHandle();
    return xQueueSend(spiRunner->psSpiQueue, &req, HAL_MAX_DELAY);
}

unsigned int spi1TransmitDma(unsigned char *data, size_t size)
{
    HAL_GPIO_WritePin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_RESET);

    assert(HAL_OK == HAL_SPI_Transmit_DMA(&hspi1, data, size));

    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    size_t wait = 5000;
    while (wait && (HAL_SPI_STATE_READY != HAL_SPI_GetState(&hspi1)))
    {
        wait--;
    }

    assert(wait);
    HAL_GPIO_WritePin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_SET);

    assert(0ULL == HAL_DMA_GetError(hspi1.hdmatx));
    assert(0ULL == HAL_SPI_GetError(&hspi1));

    return HAL_OK;
}
