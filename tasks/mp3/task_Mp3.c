#include <main.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <stdio.h>

#include <taskGui.h>
#include <taskSys.h>
#include <task_Mp3.h>
#include <task_i2s.h>

#include <core_util.h>
#include <task_ExtFlash.h>

#include <minimp3.h>

typedef struct
{
    osMessageQId mp3_queue;
} sAttrMp3; 

void taskMp3_Loop(const void *);

const osThreadDef_t ps_DefMp3 = {.name = "mp3Task",
                                 .pthread = taskMp3_Loop,
                                 .tpriority = osPriorityNormal,
                                 .instances = 0,
                                 .stacksize = 8192};
static psRun runner_mp3;

void mp3Task_Init(void)
{
    runner_mp3 = psRunNew(&ps_DefMp3, 0);
}

void taskMp3_Loop(const void *arg)
{
    vAwaitFlashReady();

    for (;;)
    {
        sTaskMsg msg;
        iRunnerReceive(runner_mp3, &msg, HAL_MAX_DELAY);
        vMp3task_fopen("0:/separator.mp3");
        vMp3task_fopen("0:/torgue1.mp3");
        vMp3task_fopen("0:/torgue2.mp3");
        vMp3task_fopen("0:/victory.mp3");
        vMp3task_fopen("0:/alarm2.mp3");
        vMp3task_fopen("0:/augh16k.mp3");
        vLogFlash(__FILE__, eLOG_LEVEL_NONE, xTaskGetTickCount());
        vLogFlash("0:/alarm.mp3", eLOG_LEVEL_NONE, xTaskGetTickCount());
    }
}

BaseType_t i32TaskMp3_SendCmd(uint16_t mp3_cmd)
{
    if (ps_thread(runner_mp3))
    {
        assert(iRunnerPost(runner_mp3, NULL, mp3_cmd));
        return pdPASS;
    }
    else
    {
        return HAL_OK;
    }
}

const char *taskMp3Name(void)
{
    return taskName(runner_mp3);
}