#include <helper.h>
#include <main.h>
#include <stdio.h>
#include <string.h>

#include <quadspi.h>
#include <taskFlash.h>

#include <hd_flash.h>
#include <stm32g4xx_hal_qspi.h>

extern I2C_HandleTypeDef hi2c1;

void taskFlashLoop(void const *argument);
void taskFlashFree(psRun run);

#define FLASH_TEST_ADDRESS (0x00)
#define FLASH_TEST_ATTEMTS (5)

const unsigned char auc_flash_write[64] = "\
Ceci est un test de la \
memoire externe flash. Caca.";

char unsigned auc_flash_read[64];

const osThreadDef_t psDefFlash = {.name = "taskImu",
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
    vRunFree(run);
}

int taskFlashIdentifyChip()
{
    if (HD_FlashIdentify())
    {
        vLog("id flash", eLOG_LEVEL_ERROR, 0);
        return -1;
    }
    else
    {
        vLog("id flash", eLOG_LEVEL_INFO, 0);
        return 0;
    }
}

int taskFlashDisableWp()
{
    unsigned int attemps = FLASH_TEST_ATTEMTS;
    unsigned int enabled = HD_FlashWriteEnabled();

    while (!enabled && attemps)
    {
        HD_FlashDisable_WP();
        osDelay(500);
        enabled = HD_FlashWriteEnabled();
        attemps--;
    }
    if (!enabled)
    {
        vLog("couldnot disable wp", eLOG_LEVEL_ERROR, 0);
    }
    else
    {
        vLog("disabled flash wp", eLOG_LEVEL_INFO, 0);
    }
    return enabled;
}

int taskFlashEnableWp()
{
    unsigned int attemps = FLASH_TEST_ATTEMTS;
    unsigned int enabled = !HD_FlashWriteEnabled();

    while (!enabled && attemps)
    {
        HD_FlashEnable_WP();
        vLog("enabling flash wp", eLOG_LEVEL_INFO, 0);
        enabled = !HD_FlashWriteEnabled();
        attemps--;
        osDelay(500);
    }
    if (enabled)
    {
        vLog("enabled flash wp", eLOG_LEVEL_INFO, 0);
    }
    else
    {
        vLog("couldnot enable wp", eLOG_LEVEL_ERROR, 0);
    }
    return !enabled;
}

int taskFlashWrite()
{
    ulTaskNotifyTake(pdTRUE, 0);
    HD_FlashWrite(FLASH_TEST_ADDRESS,
                  auc_flash_write,
                  sizeof(auc_flash_write));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    while (HD_FlashWriteInProgress())
    {
        vLog("wip...", eLOG_LEVEL_INFO, 0);
        osDelay(50);
    }
    return 0;
}

int taskFlashTest()
{
    if (!strncmp((const char *)auc_flash_write,
                 (const char *)auc_flash_read,
                 sizeof(auc_flash_read)))
    {
        vLog("yipee", eLOG_LEVEL_INFO, 0);
        return 0;
    }
    vLog("try again :(", eLOG_LEVEL_ERROR, 0);
    return -1;
}

int taskFlashRead()
{
    ulTaskNotifyTake(pdTRUE, 0);
    HD_FlashRead(FLASH_TEST_ADDRESS,
                 auc_flash_read,
                 sizeof(auc_flash_read));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return 0;
}

/**
 * @brief Function implementing the imuTask thread.
 * @param argument: Not used
 * @retval None
 */

void taskFlashLoop(void const *argument)
{
    /* Infinite loop */

    for (;;)
    {
        if (!taskFlashIdentifyChip())
        {
            taskFlashDisableWp();
            taskFlashWrite();
            taskFlashEnableWp();

            taskFlashRead();

            taskFlashTest();
        }

        osDelay(500);

        // delete:
        //   imuTaskRunDest(imu);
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