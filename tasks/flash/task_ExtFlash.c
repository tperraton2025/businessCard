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
int iExtFlash_IdentifyChip(void);
int iExtFlashTask_EnableWrite(void);
int iExtFlashTask_Test(uint32_t u32_add);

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

    MX_FATFS_Init();
    FRESULT ret = f_mount(&sFatfs, "", 0);
    assert(FR_OK == ret);
}

/**
 * @brief Function implementing the flashTask thread.
 * @param argument: Not used
 * @retval None
 */

void vExtFlashTask_Loop(void const *argument)
{
    /* Infinite loop */
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash);

    osDelay(1000);

    if (!iExtFlash_IdentifyChip())
    {
        /* for (size_t ii = 0; ii < (1 << 23); ii += 256)
        {
            iExtFlashTask_Test(ii);
            osDelay(500);
        }
        */
        vExtFlashTask_OpenUSB();
    }
    for (;;)
    {
        char *fname = NULL;

        xQueueReceive(attr->sFsMessages, &fname, HAL_MAX_DELAY);

        vRunPostStackHighWaterMark("test");

        /* switch (sFlashIo.e_enum)
        {
        case eTASK_MSG_R_DATA:
        {
            iExtFlashTask_Rdata(sFlashIo.u32_add,
                                sFlashIo.pu8_buf,
                                sFlashIo.u16_len);
            break;
        }
        case eTASK_MSG_W_DATA:
        {
            iExtFlashTask_Wdata(sFlashIo.u32_add,
                                sFlashIo.pu8_buf,
                                sFlashIo.u16_len);
            break;
        }
        default:
            break;
        } */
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

int32_t iExtFlash_f_open(const char *fname, FIL *pfile)
{
    FRESULT res;
    size_t u32_fhi = 0;
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner_flash);

    for (size_t u32_fhi = 0; u32_fhi < SFS_FILE_HANDLES; u32_fhi++)
    {
        if (!attr->f_handle[u32_fhi])
            break;
    }

    if (u32_fhi == SFS_FILE_HANDLES)
        return -1;

    attr->f_handle[u32_fhi] = malloc(sizeof(FIL));
    if (!attr->f_handle[u32_fhi])
        return -1;

    res = f_open(attr->f_handle[u32_fhi], fname, FA_READ);

    if (FR_OK == res)
    {
        vLog(fname, eLOG_LEVEL_INFO, 0U);
        pfile = attr->f_handle[u32_fhi];
        return 0;
    }
    else
    {
        vLog_Gen_strcat(fname, " not found", eLOG_LEVEL_ERROR, 0U);
        free(attr->f_handle[u32_fhi]);
        return -1;
    }
    return res;
}

int32_t iExtFlash_f_read(void *ppvfh,
                         void *pvfbuff,
                         size_t u32flen,
                         size_t *u32fread)
{
    return (int32_t)f_read((FIL *)ppvfh,
                           pvfbuff,
                           u32flen,
                           u32fread);
}

void iExtFlash_f_close(void *ppvfh)
{
    vLog("mp3: closing", eLOG_LEVEL_INFO, 0U);
    f_close(ppvfh);
}