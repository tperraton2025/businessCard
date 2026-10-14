#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <runtime.h>
#include <taskGui.h>
#include <taskSys.h>
#include <task_helpers.h>

#include <core_assert.h>

#include <gifdec.h>
#include <rodata_files.h>
#include <sGui.h>

#define GUI_MESSAGE_QUEUE_SIZE (8)

static void guiTask_loop(void const *argument);

static psRun runner_gui = NULL;
const osThreadDef_t psDefGui = {.name = "taskGui",
                                .pthread = guiTask_loop,
                                .tpriority = osPriorityRealtime,
                                .instances = 0,
                                .stacksize = 2048};

void guiTask_Init(void)
{
    runner_gui = psRunNew(&psDefGui, 0);
}

void guiTask_Free(void)
{
    vRunnerFree(runner_gui);
}

static void guiTask_loop(void const *argument)
{
    assert(!iGuiInit(psSt7789p3,
                     iSt7789p3Init,
                     rgb_18bits_formatter_h,
                     &blk,
                     &wte,
                     PIXELS_BUF_SIZE));

    // gd_GIF *gif = NULL;

    iGuiTermOpen();

    for (;;)
    {
        sTaskMsg msg;
        iRunnerReceive(runner_gui, &msg);

        iGuiTick();
        // iGuiSwitchItem(actTerm);
        runtime_init();
        runtime_start();
        if (eTASK_MSG_LOG == msg.id)
        {
            struct sLogMsg *log = (struct sLogMsg *)msg.data;
            iGuiPrintf(pccLogStr(log));
            vLogFree(log);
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
}

uint32_t uiLogPost(struct sLogMsg *log)
{
    return iRunnerPost(runner_gui, log, eTASK_MSG_LOG);
}

int32_t HD_SPI_TxCpltCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(ps_thread(runner_gui),
                           &xHigherPriorityTaskWoken);
    return 0;
}