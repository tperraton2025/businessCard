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

static void vExtFlashTask_Loop(void const *argument);

const osThreadDef_t psDefFlash = {.name = "taskflash",
                                  .pthread = vExtFlashTask_Loop,
                                  .tpriority = osPriorityIdle,
                                  .instances = 0,
                                  .stacksize = 256};
static psRun runner;

typedef struct sAttrFlash
{
    osMessageQId sFsMessages;
    osMutexId sStateMutex;
} sAttrFlash;

FATFS sFatfs;

/**
 * @brief initialises and runs
 *
 */
void flhTask_Init(void)
{
    runner = psRunNew(&psDefFlash, sizeof(sAttrFlash));

    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner);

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
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner);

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

        vRunPostStackHighWaterMark();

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
    vTaskNotifyGiveFromISR(ps_thread(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void HD_QSPI_RxCpltCallBack()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner),
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void vExtFlashTask_Req(eEnum e_enum,
                       uint8_t *pu8_buf,
                       uint32_t u32_add,
                       uint16_t u16_len)
{
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner);
    BaseType_t taskAwoken;
    sFlashIo sFlashIo = {pu8_buf,
                         u32_add,
                         u16_len,
                         e_enum};

    xQueueSendFromISR(attr->sFsMessages, &sFlashIo, &taskAwoken);
    portYIELD_FROM_ISR(taskAwoken);
}

int32_t iExtFlashTask_Ready(void)
{
    sAttrFlash *attr = (sAttrFlash *)pv_attr(runner);

    int32_t isReady = HD_Flash_Ready() &&
                      !uxQueueMessagesWaitingFromISR(attr->sFsMessages);

    return (isReady);
}