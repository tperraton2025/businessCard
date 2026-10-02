#ifndef HELPERS_H
#define HELPERS_H
#include <FreeRTOS.h>
#include <cmsis_os.h>
#include <stdint.h>
#include <task.h>
 
#ifdef ENABLE_IMU
#include <taskImu.h>
#endif
#ifdef ENABLE_FLASH
#include <task_ExtFlash.h>
#endif 
#ifdef ENABLE_I2S
#include <task_i2s.h>
#endif
#ifdef ENABLE_MP3
#include <taskMp3.h>
#endif 

#include <taskGui.h>
#include <taskSys.h>


void *pvPortMalloc(size_t);
void *pvPortCalloc(size_t, size_t);
void *pvPortRealloc(void *, size_t);

void vPortFree(void *ptr);

#define sleep(ms) osDelay(ms)
#define malloc(size) pvPortMalloc(size)
#define calloc(cnt, uls) pvPortCalloc(cnt, uls)
#define realloc(ptr, uls) pvPortRealloc(ptr, uls)

#define free(ptr) vPortFree(ptr)

typedef enum
{
    eLOG_LEVEL_START,
    eLOG_LEVEL_CMD = eLOG_LEVEL_START,
    eLOG_LEVEL_DEBUG,
    eLOG_LEVEL_INFO,
    eLOG_LEVEL_ERROR,
    eLOG_LEVEL_FATAL,
    eLOG_LEVEL_STOP,

    eTASK_MSG_START,
    eTASK_MSG_LOG,
    eTASK_MSG_SYS,
    eTASK_MSG_TICK,
    eTASK_MSG_STOP
} eTaskEnum;

typedef struct sRun *psRun;
typedef struct sTaskMsg *psTaskMsg;

typedef struct sLogMsg *psLogMsg;

int iTaskMsgQueue(osMessageQId *psQue,
                  uint32_t u32Qus,
                  uint32_t u32Its);

void vLogInit(void);
void vLogFree(psLogMsg);
void vLogTimeMs(uint32_t, uint32_t);
void vLog(const char *const, uint32_t, uint32_t);

psLogMsg vLogNew(const char *const, uint32_t, uint32_t);
const char *pccLogGetStr(void *);

struct sRun *psRunNew(const osThreadDef_t *, uint32_t);
void vRunnerFree(struct sRun *);
void *pv_attr(struct sRun *);

osThreadId ps_thread(psRun);


void vRunPostStackHighWaterMark(void);

#endif