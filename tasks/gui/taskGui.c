#include <main.h>
#include <stdint.h>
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

static void vGuiTask_loop(void const *argument);

static psRun runner_gui = NULL;
const osThreadDef_t psDefGui = {.name = "taskGui",
                                .pthread = vGuiTask_loop,
                                .tpriority = osPriorityRealtime,
                                .instances = 0,
                                .stacksize = 2048};

void vGuiTask_Init(void)
{
    runner_gui = psRunNew(&psDefGui, 0);
}

void vGuiTask_Free(void)
{
    vRunnerFree(runner_gui);
}

static void vGuiTask_loop(void const *argument)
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
        iRunnerReceive(runner_gui, &msg, HAL_MAX_DELAY);

        iGuiTick();
        // iGuiSwitchItem(actTerm);
        runtime_init();
        runtime_start();
        if (eTASK_MSG_LOG == msg.id)
        {
            const struct sLogMsg *const log = (struct sLogMsg *)msg.data;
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

uint32_t uiLogPostGui(const struct sLogMsg *const log)
{
    while (!runner_gui)
    {
        vTaskDelay(5);
    }
    assert(iRunnerPost(runner_gui, log, eTASK_MSG_LOG));
    return pdPASS;
}