#include <rodata_files.h>
#include <task_helpers.h>

#include <HD_GPIO.h>

#include <taskGui.h>
#include <taskSys.h>
#include <task_Mp3.h>
#include <task_i2s.h>

#include <core_util.h>
#include <stdio.h>

typedef struct
{
    osMessageQId psQueue_Touch;
    psPcmReq ps_pcm_req;
    pcsGpioDef touchSet;
    pcsGpioDef touchUp;
    pcsGpioDef touchDown;
} sAttr_Sys;

void sysTask_Loop(const void *);

const osThreadDef_t ps_DefSys = {.name = "startSystCtl",
                                 .pthread = sysTask_Loop,
                                 .tpriority = osPriorityHigh,
                                 .instances = 0,
                                 .stacksize = 192U};

static psRun runner;

void sysTask_Init(void)
{
    runner = psRunNew(&ps_DefSys, sizeof(sAttr_Sys));

    sAttr_Sys *atr = (sAttr_Sys *)pv_attr(runner);

    osMessageQDef(touchQueue, 8, pcsGpioDef);
    atr->psQueue_Touch = osMessageCreate(osMessageQ(touchQueue), NULL);
    atr->ps_pcm_req = psPcmRequest();

    atr->touchDown = HD_Gpio_ByName("capacitive touch down");
    atr->touchSet = HD_Gpio_ByName("capacitive touch set");
    atr->touchUp = HD_Gpio_ByName("capacitive touch up");
}

void sysTask_Loop(const void *arg)
{
    sAttr_Sys *atr = (sAttr_Sys *)pv_attr(runner);

    for (;;)
    {
        pcsGpioDef gpioDef = 0;
        uint32_t ret = xQueueReceive(atr->psQueue_Touch, &gpioDef, 1000);

        if (ret == pdPASS)
        {
            if (atr->touchSet == gpioDef)
            {
                i32TaskMp3_SendCmd(SYS_CMD_PAUSE_REPLAY);
            }
            else if (atr->touchDown == gpioDef)
            {
                i32TaskI2s_SendCmd(SYS_CMD_VOL_DOWN);
            }
            else if (atr->touchUp == gpioDef)
            {
                i32TaskI2s_SendCmd(SYS_CMD_VOL_UP);
            }

            vLog(HD_Gpio_Name(gpioDef),
                 eLOG_LEVEL_INFO,
                 0);

            vi2sTask_SendPacket(atr->ps_pcm_req,
                                (int16_t *)systemSoundClick,
                                ARRAY_DIM(systemSoundClick));
        }
    }
}

void HD_GPIO_EXTI_Callback(pcsGpioDef pcsGpioDef)
{
    sAttr_Sys *atr = (sAttr_Sys *)pv_attr(runner);

    xQueueSendFromISR(atr->psQueue_Touch,
                      &pcsGpioDef,
                      NULL);
}