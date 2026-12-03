#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <task_helpers.h>

#include <core_util.h>
#include <runtime.h>

#include <task_Logger.h>

#include "usb_device.h"
#include <core_assert.h>

#include <ff.h>
#include <ff_help.h>

int32_t i32_TaskLog_CloseFile(void);
int32_t i32_TaskLog_AppendToFile(const struct sLogMsg *const log);

sAttrLog *attrLog(void);

uint32_t i32_TaskLog_Init(void)
{
    FRESULT ret;
    attrLog()->logFile = calloc(1, sizeof(FIL));

    ret = f_open(attrLog()->logFile,
                 "0:/logfile.txt",
                 FA_OPEN_APPEND | FA_WRITE | FA_READ);
    if (FR_OK != ret)
    {
        ret = f_open(attrLog()->logFile,
                     "0:/logfile.txt",
                     FA_CREATE_NEW | FA_WRITE | FA_READ);
    }

    osSemaphoreRelease(attrLog()->startSem);
    vLog("ext flash server ready", eLOG_LEVEL_INFO, 0);
    return ret;
}

int32_t i32_LogFlashDeInit(void)
{
    osSemaphoreWait(attrLog()->startSem, HAL_MAX_DELAY);
    assert(FR_OK == f_sync(attrLog()->logFile));
    assert(FR_OK == f_close(attrLog()->logFile));
    free(attrLog()->logFile);
    return 0;
}

int32_t i32_LogTaskHandleMsg(sTaskMsg *msg)
{
    switch (msg->id)
    {
    case eTASK_MSG_LOG:
    {
        struct sLogMsg *log = (struct sLogMsg *)msg->data;
        i32_TaskLog_AppendToFile(log);
        vLogFree(log);
        break;
    }

    default:
        break;
    }
}

int32_t i32_TaskLog_DumpFile(void)
{
    char *string = calloc(1, TEST_STRING_LEN);
    char *pstring = NULL;

    f_rewind(attrLog()->logFile);
    do
    {
        pstring = f_gets(string,
                         TEST_STRING_LEN,
                         attrLog()->logFile);
        if (pstring)
        {
            char *nl = strrchr(pstring, '\n');
            if (nl)
            {
                *nl = '\0';
            }
            vLogGui(pstring, eLOG_LEVEL_NONE, 0);
        }
    } while (pstring);

    free(string);

    return 0;
}

int32_t i32_TaskLog_AppendToFile(const struct sLogMsg *const log)
{
    uint32_t bw = 0;
    uint32_t len = strlen(pccLogStr((const void *const)log));
    const char *chr = pccLogStr((const void *const)log);

    FRESULT ret = f_write(attrLog()->logFile,
                          chr,
                          len,
                          &bw);
    attrLog()->logVolume += bw;
    return ret == 0;
}

int32_t i32_LogSaveFile(void)
{
    int32_t ret = f_sync(attrLog()->logFile);
    attrLog()->logVolume = 0;
    return ret;
}