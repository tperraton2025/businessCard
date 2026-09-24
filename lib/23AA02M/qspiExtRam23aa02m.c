#include "qspiExtRam23aa02m.h"

typedef struct extRamBlock
{
    uint16_t ramPageIndex;
    uint32_t ramPageAddress;
} extRamPage_t;

typedef struct extRamManager
{
    size_t mapTop;
    extRamPage_t *ramPages;

    uint32_t cacheStartAddress;
    uint8_t cache[EXTRAM_23AA02M_PAGE_SIZE];
} extRamManager_t;

// static extRamPage_t extRamMap[32] = {0};
// static extRamManager_t extRamManager = {.mapTop = 0, .ramPages = extRamMap};

extern osThreadId extRamTaskHandle;

HAL_StatusTypeDef qspiExtRamInit(void)
{
    MX_QUADSPI1_Init();

    QSPI_CommandTypeDef qspiCmd = {0};

    qspiCmd.Instruction = EXTRAM_23AA02M_EQIO;
    qspiCmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;

    HAL_QSPI_Command_IT(&hqspi1, &qspiCmd);
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    return HAL_OK;
}

void *qspiExtRamMalloc(size_t size)
{
    void *ret = 0UL;

    /* if (extRamManager.mapTop < (EXTRAM_23AA02M_PAGE_CNT - 1))
    {
        ret = extRamManager.mapTop << EXTRAM_23AA02M_PAGE_BITS;
        extRamManager.index[extRamManager.mapTop] = ret;
        extRamManager.mapTop += 1;
    } */
    return ret;
}

void qspiExtRamFree(uint32_t data)
{
    // / extRamManager.index[data >> EXTRAM_23AA02M_PAGE_BITS] = 0;

}

HAL_StatusTypeDef qspiExtRamCmdRead(uint32_t dst, void *src, size_t size)
{
    HAL_QSPI_Receive_IT(&hqspi1, src);
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return HAL_OK;
}

HAL_StatusTypeDef qspiExtRamCmdWrite(uint32_t dst, void *src, size_t size)
{
    HAL_QSPI_Transmit_IT(&hqspi1, src);
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return HAL_OK;
}

HAL_StatusTypeDef qspiExtRamStore(uint32_t dst, void *src, size_t size)
{
    return HAL_OK;
}

HAL_StatusTypeDef qspiExtRamLoad(uint32_t dst, void *src, size_t size)
{
    return HAL_OK;
}

void HAL_QSPI_TxCpltCallback(QSPI_HandleTypeDef *hqspi)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(extRamTaskHandle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}