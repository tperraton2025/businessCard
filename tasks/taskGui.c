#define PIXELS_BUF_SIZE (1024 * 3)

#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <helper.h>
#include <runtime.h>
#include <taskGui.h>
#include <taskSys.h>

#include <core_assert.h>
#include <stm32g4xx_hal_spi.h>
#include <tim.h>

#include <gifdec.h>
#include <rodata_files.h>
#include <sGui.h>

osThreadId guiTaskHandle;

typedef struct guiTaskRunner
{
    osMessageQId sysCmdQueue;
    osMessageQId msgQueue;
    unsigned int maxRefDelay;
} guiTaskRunner_t;

typedef guiTaskRunner_t *guiTaskRunner_h;

static guiTaskRunner_h guiRunner = NULL;

static void startguiTask(void const *argument);
HAL_StatusTypeDef spi1TxDMA(const uint8_t *data, size_t size);

void guiTask_Init(void)
{
    osThreadDef(guiTask, startguiTask, osPriorityHigh, 0, 2048);
    guiTaskHandle = osThreadCreate(osThread(guiTask), NULL);
}

void guiTaskDestroy(void)
{
    if (guiRunner)
    {
        if (guiRunner->sysCmdQueue)
        {
            osMessageDelete(guiRunner->sysCmdQueue);
        }
        if (guiRunner->msgQueue)
        {
            osMessageDelete(guiRunner->msgQueue);
        }

        free(guiRunner);
    }
}

static void startguiTask(void const *argument)
{
    if (guiRunner)
    {
        goto initFailed;
    }

    guiRunner = pvPortMalloc(sizeof(guiTaskRunner_t));

    if (!guiRunner)
    {
        goto initFailed;
    }

    memset(guiRunner, 0, sizeof(guiTaskRunner_t));

    if (iTaskMsgQueue(&guiRunner->msgQueue, 32, sizeof(void *)))
    {
        goto initFailed;
    }

    if (iTaskMsgQueue(&guiRunner->sysCmdQueue, 4, sizeof(short)))
    {
        goto initFailed;
    }

    assert(!iGuiInit(psSt7789p3,
                     iSt7789p3Init,
                     rgb_18bits_formatter_h,
                     &blk,
                     &wte,
                     PIXELS_BUF_SIZE));

    // gd_GIF *gif = NULL;

    // psTerm logTerm =
    iGuiTermOpen();

    for (;;)
    {
        struct sLogMsg *msg = NULL;
        xQueueReceive(guiRunner->msgQueue, &msg, HAL_MAX_DELAY);

        iGuiTick();
        // iGuiSwitchItem(actTerm);
        runtime_init();
        runtime_start();
        if (msg)
        {
            iGuiPrintf(pccLogGetStr(msg));
            vLogFree(msg);
        }

        runtime_stop();
        runtime_eval();

        // if (!gif)
        // {
        //     gif = gd_open_gif((const char *)homer48x48, sizeof(homer48x48));
        // }
        // assert(gif);

        // if (0 == gd_get_frame(gif))
        // {
        //     gd_get_frame(gif);
        // }

        // gd_rewind(gif);
    }

initFailed:

    if (guiRunner)
    {
        guiTaskDestroy();
    }

    assert_failed((uint8_t *)__func__, __LINE__);
}

unsigned int uiLogPost(void *log)
{
    return xQueueSend(guiRunner->msgQueue, &log, HAL_MAX_DELAY);
}

int32_t HD_SPI_TxCpltCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(guiTaskHandle,
                           &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

    return 0;
}