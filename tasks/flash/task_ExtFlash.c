#include <core_assert.h>
#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <task_helpers.h>

#include <HD_ExtFlash.h>
#include <app_fatfs.h>
#include <task_ExtFlash.h>

/*             task commands          */
int32_t iExtFlash_IdentifyChip(void);
int32_t iExtFlashTask_EnableWrite(void);
int32_t iExtFlashTask_Test(uint32_t u32_add);

#define SFS_MESSAGE_QUEUE_SIZE (8)
#define SFS_FILE_HANDLES (8)

static void vExtFlashTask_Loop(void const *argument);

const osThreadDef_t psDefFlash = {.name = "taskflash",
                                  .pthread = vExtFlashTask_Loop,
                                  .tpriority = osPriorityIdle,
                                  .instances = 0,
                                  .stacksize = 256};
static psRun runner_flash;

typedef struct sAttrFlash
{
    osMessageQId sFsMessages;
    osMutexId sStateMutex;
    FIL *f_handle[SFS_FILE_HANDLES];

} sAttrFlash;

FATFS sFatfs;

/**
 * @brief initialises and runs
 *
 */
void flhTask_Init(void)
{
    runner_flash = psRunNew(&psDefFlash, sizeof(sAttrFlash));

    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash);

    iTaskMsgQueue(&attr->sFsMessages,
                  SFS_MESSAGE_QUEUE_SIZE,
                  sizeof(char *));

    attr->sStateMutex = xSemaphoreCreateMutex();
    if (!iExtFlash_IdentifyChip())
    {
        /* for (size_t ii = 0; ii < (1 << 23); ii += 256)
        {
            iExtFlashTask_Test(ii);
            osDelay(500);
        }
        */
        MX_FATFS_Init();
        FRESULT ret = f_mount(&sFatfs, "", FMOUNT_NOW);
        assert(FR_OK == ret);
    }
}

/**
 * @brief Function implementing the flashTask thread.
 * @param argument: Not used
 * @retval None
 */

void vExtFlashTask_Loop(void const *argument)
{
    /* Infinite loop */
    /* sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash); */

    /* for (size_t ii = 0; ii < (1 << 23); ii += 256)
    {
        iExtFlashTask_Test(ii);
        osDelay(500);
    }
    */

    osDelay(20 * 1000);
    vExtFlashTask_OpenUSB();

    for (;;)
    {
        osDelay(1000);
    }
}

void HD_QSPI_TxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner_flash),
                           &xHigherPriorityTaskWoken);
}

void HD_QSPI_RxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner_flash),
                           &xHigherPriorityTaskWoken);
}

void vExtFlashTask_Req(eEnum e_enum,
                       uint8_t *pu8_buf,
                       uint32_t u32_add,
                       uint16_t u16_len)
{
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash);
    sFlashIo sFlashIo = {pu8_buf,
                         u32_add,
                         u16_len,
                         e_enum};

    xQueueSendFromISR(attr->sFsMessages, &sFlashIo, NULL);
}

int32_t iExtFlashTask_Ready(void)
{
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash);

    int32_t isReady = HD_Flash_Ready() &&
                      !uxQueueMessagesWaitingFromISR(attr->sFsMessages);

    return (isReady);
}
