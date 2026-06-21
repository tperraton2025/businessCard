#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "main.h"
#include "task.h"

#include <helpers.h>
#include <string.h>
#include <gpio.h>
#include "task_spi.h"
#include "task_sys.h"
#include <stm32g4xx_hal_spi.h>
#include <spi.h>
#include <tim.h>

extern SPI_HandleTypeDef hspi1;
osThreadId spiTaskHandle;

typedef struct spiTaskRunner
{
    osMessageQId sysCmdQueue;
    osMessageQId spiDmaQueue;

} spiTaskRunner_t;

typedef spiTaskRunner_t *spiTaskRunner_h;

static spiTaskRunner_h spiRunner = NULL;

static void startSpiTask(void const *argument);
uint32_t spi1TxDMA(const uint8_t *data, size_t size);

void spiTaskInit(void)
{
    osThreadDef(spiTask, startSpiTask, osPriorityRealtime, 0, 128);
    spiTaskHandle = osThreadCreate(osThread(spiTask), NULL);
}

void spiTaskDestroy(void)
{
    if (spiRunner)
    {
        if (spiRunner->sysCmdQueue)
            osMessageDelete(spiRunner->sysCmdQueue);
        if (spiRunner->spiDmaQueue)
            osMessageDelete(spiRunner->spiDmaQueue);
        v_h_free(spiRunner);
    }
}

static void startSpiTask(void const *argument)
{
    osMessageQDef_t queueDef = {0};

    uint16_t sysCmd = 0;
    spiDmaRequest_t spiCmd = {0};
    uint32_t txDelay = 0;

    if (spiRunner)
        goto initFailed;

    spiRunner = pvPortMalloc(sizeof(spiTaskRunner_t));

    if (!spiRunner)
        goto initFailed;

    memset(spiRunner, 0, sizeof(spiTaskRunner_t));

    queueDef.queue_sz = 8;
    queueDef.item_sz = sizeof(spiDmaRequest_t);
    spiRunner->spiDmaQueue = osMessageCreate(&queueDef, NULL);
    if (!spiRunner->spiDmaQueue)
        goto initFailed;

    queueDef.queue_sz = 4;
    queueDef.item_sz = sizeof(uint16_t);
    spiRunner->sysCmdQueue = osMessageCreate(&queueDef, NULL);
    if (!spiRunner->sysCmdQueue)
        goto initFailed;

    for (;;)
    {
        xQueueReceive(spiRunner->spiDmaQueue, &spiCmd, HAL_MAX_DELAY);
        xQueueReceive(spiRunner->sysCmdQueue, &sysCmd, (TickType_t)0U);

        if (spiCmd.task)
        {
            txDelay = spi1TxDMA((uint8_t *)spiCmd.data, spiCmd.len);
            xTaskNotifyGive(spiCmd.task);
            spiCmd.task = 0;
            massert(txDelay < UINT32_MAX);
        }
    }

initFailed:
    if (spiRunner)
        spiTaskDestroy();

    assert_failed((uint8_t *)__func__, __LINE__);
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

void spi1SendDmaRequest(const uint8_t *data, size_t len)
{
    spiDmaRequest_t req = {.data = data, .len = len};
    req.task = xTaskGetCurrentTaskHandle();
    xQueueSend(spiRunner->spiDmaQueue, &req, HAL_MAX_DELAY);
}

uint32_t spi1TxDMA(const uint8_t *data, size_t size)
{
    uint32_t start = HAL_TIM_BaseReadCounter(&htim3);
    writepin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_RESET);

    massert(HAL_OK == HAL_SPI_Transmit_DMA(&hspi1, data, size));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    size_t wait = 5000;
    while (wait && (HAL_SPI_STATE_READY != HAL_SPI_GetState(&hspi1)))
    {
        wait--;
    }

    massert(wait);
    writepin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_SET);

    massert(0ULL == HAL_DMA_GetError(hspi1.hdmatx));
    massert(0ULL == HAL_SPI_GetError(&hspi1));
    return HAL_TIM_BaseReadCounter(&htim3) - start;

    // return HAL_OK;
}
