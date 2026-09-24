#include <main.h>
#include <rodata_files.h>
#include <taskHelpers.h>

#include <gpio.h>

#include <taskGui.h>
#include <taskI2s.h>
#include <taskMp3Conv.h>
#include <taskSys.h>

#include <gutil.h>
#include <stdio.h>

typedef unsigned short uint16_t;

typedef struct systemRunner
{
    osMessageQId touchQueueHandle; 
    sPcmReq_h pcmRequest;
} systemRunner_t;

typedef struct systemRunner *systemRunner_h;
systemRunner_t SysRunner;

HAL_StatusTypeDef systemTaskInit(void)
{
    osMessageQDef(touchQueue, 8, short);
    SysRunner.touchQueueHandle = osMessageCreate(osMessageQ(touchQueue), NULL);
    SysRunner.pcmRequest = sPcmRequest();

    return SysRunner.pcmRequest ? HAL_OK : HAL_ERROR;
}

#define HEAP_BYTE_STR_DEF "heap 1234567"
#define HEAP_BYTE_STR_FMT "heap %6u"
static char heapByteStr[] = HEAP_BYTE_STR_DEF;

void systemTaskLoop(void)
{
    for (;;)
    {
        unsigned short GPIO_Pin = 0;
        unsigned int ret = xQueueReceive(SysRunner.touchQueueHandle, &GPIO_Pin, 10000);

        if (ret == pdPASS)
        {
            if (GPIO_Pin == TOUCH_SET_Pin)
            {
                mp3SendCmd(SYS_CMD_PAUSE_REPLAY);
            }
            else if (GPIO_Pin == TOUCH_UP_Pin || GPIO_Pin == TOUCH_DOWN_Pin)
            {
                i2sSendCmd(GPIO_Pin == TOUCH_UP_Pin ? SYS_CMD_VOL_UP : SYS_CMD_VOL_DOWN);
            }
            vLog(gpioNameGet((unsigned int *)GPIOC, GPIO_Pin), eLOG_LEVEL_DEBUG, 0);
            i2sSendPcmPacket(SysRunner.pcmRequest, (short *)systemSoundClick, ARRAYDIM(systemSoundClick));
        }
        else
        {
            assert(sizeof(heapByteStr) > sprintf(heapByteStr, HEAP_BYTE_STR_FMT, xPortGetFreeHeapSize()));
            vLog(heapByteStr, eLOG_LEVEL_INFO, xTaskGetTickCount());
        }

    }
}

void HAL_GPIO_EXTI_Callback(unsigned short GPIO_Pin)
{
    BaseType_t pxHigherPriorityTaskWoken = 0;

    switch (GPIO_Pin)
    {
    case TOUCH_SET_Pin:
    case TOUCH_UP_Pin:
    case TOUCH_DOWN_Pin:
    {
        xQueueSendFromISR(SysRunner.touchQueueHandle, &GPIO_Pin, &pxHigherPriorityTaskWoken);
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

