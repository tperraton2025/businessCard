#include <helper.h>
#include <main.h>
#include <stdio.h>
#include <string.h>

#include <quadspi.h>
#include <taskFlash.h>

#include <HD_ExtFlash.h>
#include <stm32g4xx_hal_qspi.h>

extern I2C_HandleTypeDef hi2c1;

void taskFlashLoop(void const *argument);
void taskFlashFree(psRun run);

#define FLASH_TEST_ADDRESS (0x00)
#define FLASH_TEST_ATTEMTS (5)

const unsigned char auc_flash_write[64] = "Caca boundin";

char unsigned auc_flash_read[64];

const osThreadDef_t psDefFlash = {.name = "taskflash",
                                  .pthread = taskFlashLoop,
                                  .tpriority = osPriorityIdle,
                                  .instances = 0,
                                  .stacksize = 192};
static psRun runner;

typedef struct sAttrFlash
{
    unsigned char regAdd;
    unsigned char devId;
    unsigned char statusAux;
    unsigned char status;
    unsigned char data[2];
} sAttrFlash;

void initTaskFlash(void)
{
    MX_QUADSPI1_Init();

    runner = psRunNew(&psDefFlash, sizeof(sAttrFlash));
}

void taskFlashFree(psRun run)
{
    MX_QSPI_MspDeInit();
    vRunnerFree(run);
}

int taskFlashIdentifyChip()
{
    if (!HD_FlashIdentify())
    {
        vLog("id flash", eLOG_LEVEL_INFO, 0);
        return 0;
    }
    else
    {
        vLog("id flash", eLOG_LEVEL_ERROR, 0);
        return -1;
    }
}

int taskFlashEnableWrite()
{
    unsigned int enabled = HD_FlashWriteEnabled();

    while (!enabled)
    {
        HD_FlashEnableWrite();
        enabled = HD_FlashWriteEnabled();
    }
    if (enabled)
    {
        vLog("enabled flash wp", eLOG_LEVEL_INFO, 0);
    }
    else
    {
        vLog("couldnot disable wp", eLOG_LEVEL_ERROR, 0);
    }
    return enabled;
}

int taskFlashDisableWrite()
{
    unsigned int disabled = !HD_FlashWriteEnabled();

    while (!disabled)
    {
        HD_FlashDisableWrite();
        vLog("enabling flash wp...", eLOG_LEVEL_INFO, 0);
        disabled = !HD_FlashWriteEnabled();
        osDelay(5);
    }
    if (disabled)
    {
        vLog("disabled flash write", eLOG_LEVEL_INFO, 0);
    }
    else
    {
        vLog("couldnot disable write", eLOG_LEVEL_ERROR, 0);
    }
    return disabled;
}

int taskFlashWrite()
{
    ulTaskNotifyTake(pdTRUE, 0);
    HD_FlashWriteMem(FLASH_TEST_ADDRESS,
                     auc_flash_write,
                     sizeof(auc_flash_write));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    while (HD_FlashWriteInProgress())
    {
        vLog("wip...", eLOG_LEVEL_INFO, 0);
        osDelay(5);
    }
    return 0;
}

int taskFlashRead()
{
    ulTaskNotifyTake(pdTRUE, 0);
    HD_FlashReadMem(FLASH_TEST_ADDRESS,
                    auc_flash_read,
                    sizeof(auc_flash_read));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return 0;
}

int taskFlashTest()
{
    if (!strncmp((const char *)auc_flash_write,
                 (const char *)auc_flash_read,
                 sizeof(auc_flash_read)))
    {
        vLog((const char *)auc_flash_read, eLOG_LEVEL_INFO, 0);
        memset(auc_flash_read, 0, sizeof(auc_flash_read));
        return 0;
    }
    vLog("try again :(", eLOG_LEVEL_INFO, 0);
    return -1;
}

/**
 * @brief Function implementing the flashTask thread.
 * @param argument: Not used
 * @retval None
 */

void taskFlashLoop(void const *argument)
{
    /* Infinite loop */
    osDelay(1000);

    for (;;)
    {
        if (!taskFlashIdentifyChip())
        {
            taskFlashEnableWrite();
            
            taskFlashWrite();

            taskFlashDisableWrite();

            taskFlashRead();

            taskFlashTest();
        }

        osDelay(5000);

        // delete:
        //   flashTaskRunDest(flash);
    }
}

void HD_QSPI_TxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(psThreadFromRunner(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void HD_QSPI_RxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(psThreadFromRunner(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}