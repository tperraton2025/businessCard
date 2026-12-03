#include <core_assert.h>
#include <core_util.h>
#include <ctype.h>
#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <HD_ExtFlash.h>
#include <task_Logger.h>

/*             task commands          */

int32_t i32_TaskLog_DumpFile(void);
int32_t i32_TaskLog_Init(void);
int32_t uiLogSaveFile(void);

uint32_t uiLogToFile(const struct sLogMsg *const log);

uint32_t uiLogFlashDeInit(void);
int32_t i32_LogTaskHandleMsg(sTaskMsg *msg);

void vExtLogTask_OpenUSB(void);
void vExtLogTask_CloseUSB(void);

#define SFS_MESSAGE_QUEUE_SIZE (8)
#define SFS_FILE_HANDLES (8)
#define TEST_STRING_LEN (256)

static void vLogTask_Loop(void const *argument);

const osThreadDef_t psDefLogger = {.name = "taskflash",
                                   .pthread = vLogTask_Loop,
                                   .tpriority = osPriorityLow,
                                   .instances = 0,
                                   .stacksize = 256};
static psRun runner_log = NULL;

sAttrLog *attrLog(void)
{
    if (runner_log)
        return (sAttrLog *)pv_attr(runner_log);
    return NULL;
}

/**
 * @brief initialises and runs
 *
 */
void LogTask_Init(void)
{
    runner_log = psRunNew(&psDefLogger, sizeof(sAttrLog));
    attrLog()->startSem = xSemaphoreCreateBinary();
}

/**
 * @brief Function implementing the LogTask thread.
 * @param argument: Not used
 * @retval None
 */

void vLogTask_Loop(void const *argument)
{
    /* Infinite loop */
    i32_TaskLog_Init();

    vLogFlash(__FILE__, eLOG_LEVEL_NONE, xTaskGetTickCount());
    vLogFlash("Logger task ready", eLOG_LEVEL_NONE, xTaskGetTickCount());

    for (;;)
    {
        sTaskMsg msg;
        uint32_t ret = iRunnerReceive(runner_log, &msg, HAL_MAX_DELAY);
        if (ret)
        {
            i32_LogTaskHandleMsg(&msg);
        }
        if (attrLog()->logVolume > TASK_LOG_FS_THRESH)
        {

        }
    }
}

uint32_t uiLogPostToFile(const struct sLogMsg *const log)
{
    runner_log;
    osSemaphoreWait(attrLog()->startSem, HAL_MAX_DELAY);
    osSemaphoreRelease(attrLog()->startSem);
    assert(iRunnerPost(runner_log, log, eTASK_MSG_LOG));
    return pdPASS;
}