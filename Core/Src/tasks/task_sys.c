#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "main.h"
#include "task_i2s.h"
#include "task_mp3.h"
#include "task_sys.h"
#include "rodata_files.h"
#include "task.h"

#include <helpers.h>

extern osMessageQId touchQueueHandle;
extern osMessageQId i2sStreamReqSemHandle;

typedef struct systemRunner
{
    osMessageQId touchQueueHandle;
    pcmReq_h pcmRequest;
} systemRunner_t;

typedef struct systemRunner *systemRunner_h;
systemRunner_t SysRunner;

extern TIM_HandleTypeDef htim2;

HAL_StatusTypeDef systemTaskInit(void)
{
    SysRunner.touchQueueHandle = touchQueueHandle;
    SysRunner.pcmRequest = pcmRequest();
    HAL_TIM_Base_Start(&htim2);

    return SysRunner.pcmRequest ? HAL_OK : HAL_ERROR;
}

void systemTaskLoop(void)
{
    for (;;)
    {
        uint16_t GPIO_Pin = 0;
        xQueueReceive(SysRunner.touchQueueHandle, &GPIO_Pin, HAL_MAX_DELAY);
        if (GPIO_Pin == TOUCH1_Pin)
        {
            mp3SendCmd(SYS_CMD_PAUSE_REPLAY);
        }
        else
            i2sSendCmd(GPIO_Pin == TOUCH2_Pin ? SYS_CMD_VOL_UP : SYS_CMD_VOL_DOWN);
        i2sSendPcmPacket(SysRunner.pcmRequest, (int16_t *)systemSoundClick, ARRAYDIM(systemSoundClick));
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    BaseType_t pxHigherPriorityTaskWoken = 0;
    switch (GPIO_Pin)
    {
    case TOUCH1_Pin:
    case TOUCH2_Pin:
    case TOUCH3_Pin:
        xQueueSendFromISR(SysRunner.touchQueueHandle, &GPIO_Pin, &pxHigherPriorityTaskWoken);
        break;
    default:
        break;
    }
    if (pxHigherPriorityTaskWoken)
        portYIELD_FROM_ISR(&pxHigherPriorityTaskWoken);
}
