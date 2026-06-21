#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "main.h"
#include "task.h"

#include <helpers.h>
#include <string.h>
#include <stdint.h>
#include <gpio.h>
#include "task_spi.h"
#include "task_sys.h"
#include <lcd_driver.h>
#include <stm32g4xx_hal_spi.h>
#include <tim.h>
#include <gifdec.h>
#include <rodata_files.h>

#define BUFFER_PIXELS_CNT (1024)

extern struct lcd_driver st7789p3;

osThreadId drmTaskHandle;
extern TIM_HandleTypeDef htim2;

typedef struct drmTaskRunner
{
    osMessageQId sysCmdQueue;
    osMessageQId drmDispQueue;
    unsigned int maxRefDelay;
    uint8_t *pixelBuffer;
} drmTaskRunner_t;

typedef drmTaskRunner_t *drmTaskRunner_h;

static drmTaskRunner_h drmRunner = NULL;

static void startdrmTask(void const *argument);
HAL_StatusTypeDef spi1TxDMA(const uint8_t *data, size_t size);

void drmTaskInit(void)
{
    osThreadDef(drmTask, startdrmTask, osPriorityHigh, 0, 2048);
    drmTaskHandle = osThreadCreate(osThread(drmTask), NULL);
}

void drmTaskDestroy(void)
{
    if (drmRunner)
    {
        if (drmRunner->sysCmdQueue)
            osMessageDelete(drmRunner->sysCmdQueue);
        if (drmRunner->drmDispQueue)
            osMessageDelete(drmRunner->drmDispQueue);
        if (drmRunner->pixelBuffer)
            v_h_free(drmRunner);

        v_h_free(drmRunner);
    }
}

static void startdrmTask(void const *argument)
{
    osMessageQDef_t queueDef = {0};

    if (drmRunner)
        goto initFailed;

    drmRunner = pvPortMalloc(sizeof(drmTaskRunner_t));

    if (!drmRunner)
        goto initFailed;

    memset(drmRunner, 0, sizeof(drmTaskRunner_t));

    queueDef.queue_sz = 4;
    queueDef.item_sz = sizeof(spiDmaRequest_t);
    drmRunner->drmDispQueue = osMessageCreate(&queueDef, NULL);
    if (!drmRunner->drmDispQueue)
        goto initFailed;

    queueDef.queue_sz = 4;
    queueDef.item_sz = sizeof(uint16_t);
    drmRunner->sysCmdQueue = osMessageCreate(&queueDef, NULL);
    if (!drmRunner->sysCmdQueue)
        goto initFailed;

    st7789p3.init(&st7789p3);
    // gd_GIF *gif = NULL;
    uint8_t color = 0xff;

    osDelay(100);

    TickType_t previousWakeTime = xTaskGetTickCount();

    for (;;)
    {
        previousWakeTime = xTaskGetTickCount();

        unsigned int start = HAL_TIM_BaseReadCounter(&htim2);

        //  if (!gif)
        //      gif = gd_open_gif((const char *)homer48x48, sizeof(homer48x48));
        //  massert(gif);

        // if (0 == gd_get_frame(gif))
        //     gd_get_frame(gif);

        if (!drmRunner->pixelBuffer)
            drmRunner->pixelBuffer = pvPortMalloc(BUFFER_PIXELS_CNT * 3/* 3 * gif->fw * gif->fh */);
        massert(drmRunner->pixelBuffer);
        color = color ? 0x00 : 0xff;
        memset(drmRunner->pixelBuffer, color, BUFFER_PIXELS_CNT * 3/* 3 * gif->fw * gif->fh */);
        // massert(!st7789p3.resize(&st7789p3, st7789p3.xstart, st7789p3.xend + st7789p3.xstart, st7789p3.ystart, st7789p3.yend - st7789p3.ystart));
        st7789p3.fill(&st7789p3, drmRunner->pixelBuffer, BUFFER_PIXELS_CNT);

        //  while (1 == gd_get_frame(gif))
        //  {
        //      gd_render_frame(gif, drmRunner->pixelBuffer);
        //      // massert(!st7789p3.resize(&st7789p3, gif->fx, gif->fw, gif->fy, gif->fh));
        //      // st7789p3.draw(&st7789p3, drmRunner->pixelBuffer, 3 * gif->fw * gif->fh);
        osDelayUntil(&previousWakeTime, 1000);
        //  }
        //
        //  gd_rewind(gif);
        //
        unsigned int end = HAL_TIM_BaseReadCounter(&htim2);
        unsigned int delay = start > end ? end - start : UINT32_MAX - start + end;

        drmRunner->maxRefDelay = delay > drmRunner->maxRefDelay ? delay : drmRunner->maxRefDelay;
    }

initFailed:
    if (drmRunner)
        drmTaskDestroy();

    assert_failed((uint8_t *)__func__, __LINE__);
}