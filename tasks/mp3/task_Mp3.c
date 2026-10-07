#include <main.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <stdio.h>

#include <taskGui.h>
#include <taskSys.h>
#include <task_Mp3.h>
#include <task_i2s.h>

#include <core_util.h>

#include <rodata_files.h>

#include "ff.h"

typedef struct
{
    osMessageQId mp3_queue;

    uint16_t mp3_cmd;
} sAttr_Mp3Task;

void taskMp3_Loop(const void *);

const osThreadDef_t ps_DefMp3 = {.name = "mp3Task",
                                 .pthread = taskMp3_Loop,
                                 .tpriority = osPriorityNormal,
                                 .instances = 0,
                                 .stacksize = 5120U};
static psRun runner_mp3;

void mp3Task_Init(void)
{
    runner_mp3 = psRunNew(&ps_DefMp3, sizeof(sAttr_Mp3Task));

    sAttr_Mp3Task *atr = (sAttr_Mp3Task *)pv_attr(runner_mp3);

    iTaskMsgQueue(&atr->mp3_queue, 4, sizeof(uint16_t));
}

void taskMp3_Loop(const void *arg)
{
    sAttr_Mp3Task *atr = (sAttr_Mp3Task *)pv_attr(runner_mp3);

    for (;;)
    {
        xQueueReceive(atr->mp3_queue, &atr->mp3_cmd, (TickType_t)HAL_MAX_DELAY);
        vMp3task_fopen("0:/augh_16k.mp3");
    }
}

BaseType_t i32TaskMp3_SendCmd(uint16_t mp3_cmd)
{
    if (ps_thread(runner_mp3))
    {
        return xQueueSend(((sAttr_Mp3Task *)pv_attr(runner_mp3))->mp3_queue,
                          &mp3_cmd, 0);
    }
    else
    {
        return HAL_OK;
    }
}