#ifndef TASK_LOGGER_H
#define TASK_LOGGER_H

#include <app_fatfs.h>
#include <ff_help.h>
#include <stdint.h>
#include <task_helpers.h>

#define TEST_STRING_LEN (256)

#define TASK_LOG_UI_THRESH (64)
#define TASK_LOG_FS_THRESH (256)

void LogTask_Init(void); 

typedef struct sAttrLog
{
    FIL *logFile;
    osSemaphoreId startSem;
    uint32_t logVolume;

} sAttrLog;


#endif