#ifndef TASKS_HELPERS_H
#define TASKS_HELPERS_H
#include <FreeRTOS.h>
#include <cmsis_os.h>
#include <task.h>

void *pvPortMalloc(size_t);
void *pvPortCalloc(size_t, size_t);
void *pvPortRealloc(void *, size_t);

void vPortFree(void *ptr);
void guiAssert(int expr, char *file, unsigned int line);

#define sleep(ms) osDelay(ms)
#define malloc(size) pvPortMalloc(size)
#define calloc(cnt, uls) pvPortCalloc(cnt, uls)
#define realloc(ptr, uls) pvPortRealloc(ptr, uls)

#define free(ptr) vPortFree(ptr)
#define assert(expr) guiAssert((int)(expr), __FILE__, __LINE__)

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

int iTaskMsgQueue(osMessageQId *psQue,
                  unsigned int uiQus,
                  unsigned int uiIts);

struct sLogMsg *vLogNew(const char *const str,
                        unsigned int severity,
                        unsigned int timestamp);
void vLogFree(struct sLogMsg *log);
void vLog(const char *const str,
          unsigned int severity,
          unsigned int timestamp);
void vLogTimeMs(unsigned int uiMs,
                unsigned int severity);
const char *pccLogGet(void *ptr);

typedef struct sRun *psRun;
struct sRun *psRunNew(const osThreadDef_t *thdef,
                      unsigned int attrSz);
void vRunFree(struct sRun *run);
void *pvRunAttr(struct sRun *run);

#endif