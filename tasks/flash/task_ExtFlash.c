#include <core_assert.h>
#include <core_util.h>
#include <ctype.h>
#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <HD_ExtFlash.h>
#include <task_ExtFlash.h>

/*             task commands          */

uint32_t uiFlashInit(void);
uint32_t uiOpenLogFile(void);

uint32_t uiTaskFlashDeInit(void);
int32_t i32_FlashTaskHandleMsg(sTaskMsg *msg);

void vExtFlashTask_OpenUSB(void);
void vExtFlashTask_CloseUSB(void);

#define SFS_MESSAGE_QUEUE_SIZE (8)
#define SFS_FILE_HANDLES (8)
#define TEST_STRING_LEN (256)

static void vExtFlashTask_Loop(void const *argument);

const osThreadDef_t psDefFlash = {.name = "taskflash",
                                  .pthread = vExtFlashTask_Loop,
                                  .tpriority = osPriorityLow,
                                  .instances = 0,
                                  .stacksize = 256};
static psRun runner_flash = NULL;

sAttrFlash *attrFlash(void)
{
    return (sAttrFlash *)pv_attr(runner_flash);
}

/**
 * @brief initialises and runs
 *
 */
void flashTask_Init(void)
{
    runner_flash = psRunNew(&psDefFlash, sizeof(sAttrFlash));
    sAttrFlash *attr = attrFlash();
    attr->startSem = xSemaphoreCreateBinary();
}

/**
 * @brief Function implementing the flashTask thread.
 * @param argument: Not used
 * @retval None
 */

void vExtFlashTask_Loop(void const *argument)
{
    /* Infinite loop */
    sAttrFlash *attr = attrFlash();

    MX_FATFS_Init();

    iTaskFlash_Init();

    vExtFlashTask_OpenUSB();
    xTaskNotifyWait(TASK_NOTIFY_EJECT,
                    TASK_NOTIFY_EJECT,
                    NULL,
                    HAL_MAX_DELAY);

    vExtFlashTask_CloseUSB();

    uiFlashInit();

    vLogFlash(__FILE__, eLOG_LEVEL_NONE, xTaskGetTickCount());
    vLogFlash("file server ready", eLOG_LEVEL_NONE, xTaskGetTickCount());

    for (;;)
    {
        sTaskMsg msg;
        iRunnerReceive(runner_flash, &msg, HAL_MAX_DELAY);
        i32_FlashTaskHandleMsg(&msg);
    }
}

void HD_QSPI_TxCpltCallBack()
{
    BaseType_t task = pdFALSE;
    xTaskGenericNotifyFromISR(ps_thread(runner_flash),
                              TASK_NOTIFY_QSPIW,
                              eSetBits,
                              NULL,
                              &task);
    portYIELD_FROM_ISR(task);
}

void HD_QSPI_RxCpltCallBack()
{
    BaseType_t task = pdFALSE;
    xTaskGenericNotifyFromISR(ps_thread(runner_flash),
                              TASK_NOTIFY_QSPIR,
                              eSetBits,
                              NULL,
                              &task);
    portYIELD_FROM_ISR(task);
}

void vtask_ExtFlashEject(void)
{
    BaseType_t task = 0;
    xTaskGenericNotifyFromISR(ps_thread(runner_flash),
                              TASK_NOTIFY_EJECT,
                              eSetBits,
                              NULL,
                              &task);
    portYIELD_FROM_ISR(task);
}

uint32_t uiFlashInit(void)
{
    FRESULT ret;
    sAttrFlash *attr = attrFlash();
    assert(attr);

    if (!attr->fs)
    {
        attr->fs = calloc(1, sizeof(FATFS));
        assert(attr->fs);
        ret = f_mount(attr->fs, "0:/", 0);
        vLog("ext flash server ready", eLOG_LEVEL_INFO, 0);
        osSemaphoreRelease(attrFlash()->startSem);
        return ret;
    }

    return ret;
}

uint32_t uiTaskFlashDeInit(void)
{
    FRESULT ret;
    sAttrFlash *attr = attrFlash();

    osSemaphoreWait(attrFlash()->startSem, HAL_MAX_DELAY);
    ret = f_mount(NULL, "0:/", 0);

    free(attr->fs);
    return ret;
}

int32_t i32_FlashTaskHandleMsg(sTaskMsg *msg)
{
    switch (msg->id)
    {
    case eTASK_MSG_LOG:
    {
        struct sLogMsg *log = (struct sLogMsg *)msg->data;
        vLogFree(log);
        break;
    }

    default:
        break;
    }
}

void vAwaitFlashReady()
{
    osSemaphoreWait(attrFlash()->startSem, HAL_MAX_DELAY);
    osSemaphoreRelease(attrFlash()->startSem);
}