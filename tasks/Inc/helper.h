#ifndef HELPERS_H
#define HELPERS_H
#include <FreeRTOS.h>
#include <cmsis_os.h>
#include <task.h>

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
    eTASK_MSG_TICK,
    eTASK_MSG_STOP
} eTaskEnum;

typedef struct sTaskMsg *psTaskMsg;

int iTaskMsgQueue(osMessageQId *,
                  unsigned int,
                  unsigned int);

void vLogInit(void);
struct sLogMsg *vLogNew(const char *const,
                        unsigned int,
                        unsigned int);
void vLogFree(struct sLogMsg *);
void vLog(const char *const,
          unsigned int,
          unsigned int);
void vLogTimeMs(unsigned int,
                unsigned int);
const char *pccLogGetStr(void *);

typedef struct sRun *psRun;
struct sRun *psRunNew(const osThreadDef_t *,
                      unsigned int);
void vRunFree(struct sRun *);
void *pvRunAttr(struct sRun *);

#endif