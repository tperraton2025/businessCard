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
#include <main.h>
#include <taskHelpers.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <qspiExtRam23aa02m.h>
#include <quadspi.h>
#include <tasks.h>
#include <tim.h>
#include <usb_device.h>

#include <rodata_files.h>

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
extern osThreadId i2sTaskHandle; 
osThreadId mp3TaskHandle;
osThreadId extRamTaskHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void startI2sTask(void const *argument);
void StartImuTask(void const *argument);
void startMp3Task(void const *argument);
void startSystCtl(void const *argument);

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
void MX_FREERTOS_Init(void)
{
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* definition and creation of pcmBuffMutex_1 */

  /* definition and creation of pcmBuffMutex_2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* definition and creation of touchQueue */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of i2sTask */
  osThreadDef(i2sTask, startI2sTask, osPriorityRealtime, 0, 128U);
  i2sTaskHandle = osThreadCreate(osThread(i2sTask), NULL);

  /* definition and creation of imuTask */ 
  runImuInit();

  /* definition and creation of mp3Task */
  osThreadDef(mp3Task, startMp3Task, osPriorityNormal, 0, 5120U);
  mp3TaskHandle = osThreadCreate(osThread(mp3Task), NULL);

  /* definition and creation of extRamTask */
  osThreadDef(extRamTask, startSystCtl, osPriorityHigh, 0, 192U);
  extRamTaskHandle = osThreadCreate(osThread(extRamTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  spiTaskInit();
  guiTaskInit();
  /* USER CODE END RTOS_THREADS */
}

/* USER CODE BEGIN Header_startI2sTask */
/**
 * @brief  Function implementing the i2sTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_startI2sTask */
void startI2sTask(void const *argument)
{
  /* init code for USB_Device */
  /* USER CODE BEGIN startI2sTask */
  if (HAL_OK != i2sTaskInit())
  {
    vTaskDelete(NULL);
  }
  /* Infinite loop */
  i2sTaskPcmLoop();
  /* USER CODE END startI2sTask */
}
 
/* USER CODE BEGIN Header_startMp3Task */
/**
 * @brief Function implementing the mp3Task thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_startMp3Task */
void startMp3Task(void const *argument)
{
  /* USER CODE BEGIN startMp3Task */
  mp3TaskRunner_h runner = mp3TaskInit();
  /* Infinite loop */
  for (;;)
  {
    mp3TaskDecode(runner, torgue, torgue + sizeof(torgue));
  }
  /* USER CODE END startMp3Task */
}

/* USER CODE BEGIN Header_startSystCtl */
/**
 * @brief Function implementing the extRamTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_startSystCtl */
void startSystCtl(void const *argument)
{
  /* USER CODE BEGIN startSystCtl */
  systemTaskInit();
  // /* Infinite loop */
  systemTaskLoop();
  /* USER CODE END startSystCtl */
}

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
