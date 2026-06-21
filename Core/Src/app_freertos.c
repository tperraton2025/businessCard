/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : app_freertos.c
 * Description        : Code for freertos applications
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <usb_device.h>
#include <quadspi.h>
#include <23AA02M/qspiExtRam23aa02m.h>

#include <task_mp3.h>
#include <task_imu.h>
#include <task_spi.h>
#include <task_i2s.h>
#include <task_sys.h>
#include <task_drm.h>
#include <tim.h>
#include <rodata_files.h>

extern QSPI_HandleTypeDef hqspi1;

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
osThreadId i2sTaskHandle;
osThreadId imuTaskHandle;
osThreadId mp3TaskHandle;
osThreadId extRamTaskHandle;
osMessageQId touchQueueHandle;
osMutexId pcmBuffMutex_1Handle;
osMutexId pcmBuffMutex_2Handle;
osSemaphoreId i2sStreamReqSemHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void startI2sTask(void const * argument);
void StartImuTask(void const * argument);
void startMp3Task(void const * argument);
void startExtRamTask(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationTickHook(void);

/* USER CODE BEGIN 3 */

__weak void vApplicationTickHook(void)
{
  /* This function will be called by each tick interrupt if
  configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
  added here, but the tick hook is called from an interrupt context, so
  code must not attempt to block, and only the interrupt safe FreeRTOS API
  functions can be used (those that end in FromISR()). */
}
/* USER CODE END 3 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* definition and creation of pcmBuffMutex_1 */
  osMutexDef(pcmBuffMutex_1);
  pcmBuffMutex_1Handle = osMutexCreate(osMutex(pcmBuffMutex_1));

  /* definition and creation of pcmBuffMutex_2 */
  osMutexDef(pcmBuffMutex_2);
  pcmBuffMutex_2Handle = osMutexCreate(osMutex(pcmBuffMutex_2));

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* definition and creation of i2sStreamReqSem */
  osSemaphoreDef(i2sStreamReqSem);
  i2sStreamReqSemHandle = osSemaphoreCreate(osSemaphore(i2sStreamReqSem), 4);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* definition and creation of touchQueue */
  osMessageQDef(touchQueue, 8, uint16_t);
  touchQueueHandle = osMessageCreate(osMessageQ(touchQueue), NULL);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of i2sTask */
  osThreadDef(i2sTask, startI2sTask, osPriorityRealtime, 0, 128);
  i2sTaskHandle = osThreadCreate(osThread(i2sTask), NULL);

  /* definition and creation of imuTask */
  osThreadDef(imuTask, StartImuTask, osPriorityAboveNormal, 0, 128);
  imuTaskHandle = osThreadCreate(osThread(imuTask), NULL);

  /* definition and creation of mp3Task */
  osThreadDef(mp3Task, startMp3Task, osPriorityNormal, 0, 8192);
  mp3TaskHandle = osThreadCreate(osThread(mp3Task), NULL);

  /* definition and creation of extRamTask */
  osThreadDef(extRamTask, startExtRamTask, osPriorityHigh, 0, 128);
  extRamTaskHandle = osThreadCreate(osThread(extRamTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  spiTaskInit();
  drmTaskInit();
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_startI2sTask */
/**
 * @brief  Function implementing the i2sTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_startI2sTask */
void startI2sTask(void const * argument)
{
  /* init code for USB_Device */
  MX_USB_Device_Init();
  /* USER CODE BEGIN startI2sTask */
  if (HAL_OK != i2sTaskInit())
    vTaskDelete(NULL);
  /* Infinite loop */
  i2sTaskPcmLoop();
  /* USER CODE END startI2sTask */
}

/* USER CODE BEGIN Header_StartImuTask */
/**
 * @brief Function implementing the imuTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartImuTask */
void StartImuTask(void const * argument)
{
  /* USER CODE BEGIN StartImuTask */
  imuTaskRunner_h imu = imuTaskInit();
  if (!imu)
    goto kill;
  /* Infinite loop */
  for (;;)
  {
    osDelay(1000);
    imuTaskOutput(imu);
  }

// delete:
//   imuTaskRunnerDest(imu);
kill:
  vTaskDelete(NULL);
  /* USER CODE END StartImuTask */
}

/* USER CODE BEGIN Header_startMp3Task */
/**
 * @brief Function implementing the mp3Task thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_startMp3Task */
void startMp3Task(void const * argument)
{
  /* USER CODE BEGIN startMp3Task */
  mp3TaskRunner_h runner = mp3TaskInit();
  /* Infinite loop */
  for (;;)
  {
    mp3TaskDecode(runner, torgue2, torgue2 + sizeof(torgue2));
    osDelay(portTICK_PERIOD_MS * 1000 * 5);
  }
  /* USER CODE END startMp3Task */
}

/* USER CODE BEGIN Header_startExtRamTask */
/**
 * @brief Function implementing the extRamTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_startExtRamTask */
void startExtRamTask(void const * argument)
{
  /* USER CODE BEGIN startExtRamTask */
  systemTaskInit();
  /* Infinite loop */
  systemTaskLoop();
  /* USER CODE END startExtRamTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void *pvPortCalloc(size_t xBlockCount, size_t xWantedSize)
{
  void *ret = pvPortMalloc(xBlockCount * xWantedSize);
  if (!ret)
    return NULL;
  memset(ret, (int)0, xBlockCount * xWantedSize);
  return ret;
}

void *pvPortRealloc(void *ptr, size_t xWantedSize)
{
  if (!ptr || !xWantedSize)
    return ptr;

  void *ret = pvPortCalloc(1, xWantedSize);
  massert(ret);
  memcpy(ret, ptr, xWantedSize >> 1);

  vPortFree(ptr);
  return ret;
}

/* USER CODE END Application */

