#include <ansi.h>
#include <task_helpers.h>

#include <sString.h>
#include <tasks.h>

#include <stdio.h>
#include <string.h>

#include <core_assert.h>

#define TASK_QUEUE_SIZE (16U)

struct sRun
{
  osThreadId id;
  osMessageQId qid;
  char *name;
  void *attr;
};

struct sRun *psRunNew(const osThreadDef_t *thdef,
                      uint32_t attrSz)
{
  struct sRun *ret = malloc(sizeof(struct sRun));
  assert(ret);
  memset(ret, 0, sizeof(struct sRun));

  if (attrSz)
  {
    ret->attr = malloc(attrSz);
    assert(ret->attr);
    memset(ret->attr, 0, attrSz);
    assert(ret->attr);
  }

  ret->id = osThreadCreate(thdef, NULL);

  assert(!iTaskMsgQueue(&ret->qid,
                        TASK_QUEUE_SIZE,
                        sizeof(sTaskMsg)));

  return ret;
}

void vRunnerFree(struct sRun *run)
{
  free(run->attr);
  free(run);
}

uint32_t iRunnerPost(struct sRun *psRun, const void *const pvMsg, eEnum eType)
{
  sTaskMsg msg = {.id = eType, .data = (void *)pvMsg};
  return xQueueGenericSend(psRun->qid,
                           &msg,
                           portMAX_DELAY,
                           queueSEND_TO_BACK);
}

uint32_t iRunnerReceive(struct sRun *psRun, sTaskMsg *sTaskMsg)
{
  return xQueueReceive(psRun->qid, sTaskMsg, portMAX_DELAY);
}

int32_t iTaskMsgQueue(osMessageQId *psQue,
                      uint32_t u32Qus,
                      uint32_t u32Its)
{
  osMessageQDef_t queueDef = {.item_sz = u32Its, .queue_sz = u32Qus};
  *psQue = osMessageCreate(&queueDef, NULL);
  return (NULL == *psQue);
}

void *pv_attr(struct sRun *run)
{
  return (run)->attr;
}

osThreadId ps_thread(psRun psRun)
{
  return psRun->id;
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
  while (1)
  {
  }
}

/**
 * @brief  FreeRTOS initialization
 * @param  None
 * @retval None
 */
void MX_FREERTOS_Init(void)
{
  /* Create the thread(s) */

  guiTask_Init();
  sysTask_Init();

#ifdef ENABLE_IMU
  imuTask_Init();
#endif
#ifdef ENABLE_FLASH
  flhTask_Init();
#endif
#ifdef ENABLE_I2S
  i2sTask_Init();
#endif
#ifdef ENABLE_MP3
  mp3Task_Init();
#endif
  /* add threads, ... */
}

/* Hook prototypes */
void vApplicationTickHook(void);

/* USER CODE BEGIN 3 */

__attribute__((weak)) void vApplicationTickHook(void)
{
  /* This function will be called by each tick interrupt if
  configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
  added here, but the tick hook is called from an interrupt context, so
  code must not attempt to block, and only the interrupt safe FreeRTOS API
  functions can be used (those that end in FromISR()). */
}
/* USER CODE END 3 */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void *pvPortCalloc(size_t xBlockCount, size_t xWantedSize)
{
  void *ret = pvPortMalloc(xBlockCount * xWantedSize);
  if (!ret)
  {
    return NULL;
  }
  memset(ret, (int)0, xBlockCount * xWantedSize);
  return ret;
}

void *pvPortRealloc(void *ptr, size_t xWantedSize)
{
  if (!ptr || !xWantedSize)
  {
    return ptr;
  }

  void *ret = pvPortCalloc(1, xWantedSize);
  assert(ret);
  memcpy(ret, ptr, xWantedSize >> 1);

  vPortFree(ptr);
  return ret;
}
/* USER CODE END Application */