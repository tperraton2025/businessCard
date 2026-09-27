#include "hd_23AA02M.h"

typedef struct extRamBlock
{
    unsigned short ramPageIndex;
    unsigned int ramPageAddress;
} extRamPage_t;

typedef struct extRamManager
{
    size_t mapTop;
    extRamPage_t *ramPages;

    unsigned int cacheStartAddress;
    unsigned char cache[EXTRAM_23AA02M_PAGE_SIZE];
} extRamManager_t;

int qspiExtRamInit(void)
{
    MX_QUADSPI1_Init();

    QSPI_CommandTypeDef qspiCmd = {0};

    qspiCmd.Instruction = EXTRAM_23AA02M_EQIO;
    qspiCmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;

    return HAL_QSPI_Command_IT(&hqspi1, &qspiCmd);
}

void qspiExtRamFree(unsigned int data)
{
    // / extRamManager.index[data >> EXTRAM_23AA02M_PAGE_BITS] = 0;
}

int HD_ExtRamCmd(unsigned int dst, void *src, size_t size)
{
    return HAL_QSPI_Receive_IT(&hqspi1, src);
}

int HD_ExtRamData(unsigned int dst, void *src, size_t size)
{
    return HAL_OK;
}

void HAL_QSPI_TxCpltCallback(QSPI_HandleTypeDef *hqspi)
{
    if (&hqspi1 == hqspi)
    {
        HD_ExtRamTxCpltCallBack();
    }
}

__attribute__((weak)) void HD_ExtRamTxCpltCallBack(void) {}