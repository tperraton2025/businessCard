#include <helper.h>
#include <main.h>
#include <rodata_files.h>

#include <HD_GPIO.h>

#include <taskGui.h>
#include <taskMp3.h>
#include <taskSys.h>
#include <task_i2s.h>

#include <core_util.h>
#include <stdio.h>

typedef struct
{
    osMessageQId psQueue_Touch;
    psPcmReq ps_pcm_req;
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

    osMessageQDef(touchQueue, 8, uint16_t);
    atr->psQueue_Touch = osMessageCreate(osMessageQ(touchQueue), NULL);
    atr->ps_pcm_req = sPcmRequest();
}

void sysTask_Loop(const void *arg)
{
    sAttr_Sys *atr = (sAttr_Sys *)pv_attr(runner);

    for (;;)
    {
        uint16_t GPIO_Pin = 0;
        uint32_t ret = xQueueReceive(atr->psQueue_Touch, &GPIO_Pin, 1000);

        if (ret == pdPASS)
        {
            if (GPIO_Pin == TOUCH_SET_Pin)
            {
                u32_TaskMp3_SendCmd(SYS_CMD_PAUSE_REPLAY);
            }
            else if (GPIO_Pin == TOUCH_UP_Pin || GPIO_Pin == TOUCH_DOWN_Pin)
            {
                u32_TaskI2s_SendCmd(GPIO_Pin == TOUCH_UP_Pin ? SYS_CMD_VOL_UP : SYS_CMD_VOL_DOWN);
            }
            
            vLog(HD_Gpio_ExtiName(GPIO_Pin),
                 eLOG_LEVEL_DEBUG,
                 0);

            vi2sTask_SendPacket(atr->ps_pcm_req,
                                (int16_t *)systemSoundClick,
                                ARRAY_DIM(systemSoundClick));
        }
    }
}

void HD_GPIO_EXTI_Callback(uint16_t u16_pin)
{
    BaseType_t pxHigherPriorityTaskWoken = 0;
    sAttr_Sys *atr = (sAttr_Sys *)pv_attr(runner);

    switch (u16_pin)
    {
    case TOUCH_SET_Pin:
    case TOUCH_UP_Pin:
    case TOUCH_DOWN_Pin:
    {
        xQueueSendFromISR(atr->psQueue_Touch,
                          &u16_pin,
                          &pxHigherPriorityTaskWoken);
        break;
    }
    default:
        break;
    }
    if (pxHigherPriorityTaskWoken)
    {
        portYIELD_FROM_ISR(&pxHigherPriorityTaskWoken);
    }
}