#ifndef HELPERS_H
#define HELPERS_H
#include <FreeRTOS.h>
#include <cmsis_os.h>
#include <stdint.h>
#include <task.h>

#define TASK_NOTIFY_QUEUE_READY (0x80000000)
typedef enum eEnum
{
  eLOG_LEVEL_START,
  eLOG_LEVEL_NONE = eLOG_LEVEL_START,
  eLOG_LEVEL_CMD,
  eLOG_LEVEL_DEBUG,
  eLOG_LEVEL_INFO,
  eLOG_LEVEL_ERROR,
  eLOG_LEVEL_FATAL,
  eLOG_LEVEL_END,

  eTASK_MSG_START,
  eTASK_MSG_LOG = eTASK_MSG_START,
  eTASK_MSG_SYS,
  eTASK_MSG_TICK,
  eTASK_MSG_KILL,
  eTASK_MSG_PCM,
  eTASK_MSG_END,

  eTASK_CMD_START,
  eTASK_CMD_NONE = eTASK_CMD_START,
  eTASK_CMD_VOL_UP,
  eTASK_CMD_VOL_DOWN,
  eTASK_CMD_I2S_HZ,
  eTASK_CMD_PAUSE_REPLAY,
  eTASK_CMD_STOP,
  eTASK_CMD_END,
} eEnum;

typedef struct
{
  eEnum id;
  void *data;
} sTaskMsg;

void *pvPortMalloc(size_t);
void *pvPortCalloc(size_t, size_t);
void *pvPortRealloc(void *, size_t);

void vPortFree(void *ptr);

#define sleep(ms) osDelay(ms)
#define malloc(size) pvPortMalloc(size)
#define calloc(cnt, uls) pvPortCalloc(cnt, uls)
#define realloc(ptr, uls) pvPortRealloc(ptr, uls)

#define free(ptr) vPortFree(ptr)

typedef struct sRun *psRun;
typedef struct sTaskMsg *psTaskMsg;

typedef struct sLogMsg *psLogMsg;

int32_t iTaskMsgQueue(osMessageQId *psQue,
                      uint32_t u32Qus,
                      uint32_t u32Its);

void vLogInit(void);
void vLogFree(const struct sLogMsg *const);
void vLog(const char *const, uint32_t, uint32_t);
void vLogGui(const char *const str,
             uint32_t severity,
             uint32_t timestamp);
void vLogFlash(const char *const str,
               uint32_t severity,
               uint32_t timestamp);

const char *pccLogStr(const void *const);
struct sRun *psRunNew(const osThreadDef_t *, uint32_t);

void vRunnerFree(struct sRun *);
void *pv_attr(struct sRun *);
const char *taskName(psRun psRunner);
osThreadId ps_thread(psRun);

int32_t uiRegisterPoster(void *poster);
int32_t uiUnregisterPoster(void *poster);
uint32_t uiLogPostGui(const struct sLogMsg *const log);
uint32_t uiLogPostToFile(const struct sLogMsg *const log);

void vRunPostStackHighWaterMark(const char *const name);
void vRunPostFreeHeap(void);
void vRunPostLowestFreeHeap(void);

void vLog_Gen_u32(const char *const, uint32_t);
void vLog_Gen_strcat(const char *const,
                     const char *const,
                     uint32_t,
                     uint32_t);

uint32_t iRunnerPost(struct sRun *psRun, const void *const pvMsg, eEnum eType);
uint32_t iRunnerReceive(struct sRun *psRun, sTaskMsg *sTaskMsg, uint32_t delay);
#endif