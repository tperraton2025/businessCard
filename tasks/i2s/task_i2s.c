
#include <main.h>

#include <task_helpers.h>
#include <stdint.h>
#include <taskSys.h>
#include <task_i2s.h>

#include <HD_I2S.h>

#include <core_util.h>
#include <string.h>

#define FRAME_DURATION_IN_MS ((FRAME_SAMPLES_CNT * 1000U) / I2S_AUDIOFREQ_22K)

typedef struct sPcmReq
{
    int16_t *pu16_data;
    size_t u32_samples;
    TaskHandle_t task;
} sPcmReq;

typedef struct pcmBuffer
{
    uint32_t pcmReqCounter;
    int16_t data[PCM_MAX_SAMPLES];
    size_t u32_samples;
} pcmBuffer_t;

typedef struct sAttr_I2s
{
    osMessageQId i2sTxQueue;
    osMessageQId sysCmdQueue;

    uint32_t bufId;
    pcmBuffer_t *buff[I2S_RUNNER_PCM_CNT];
    uint16_t i2sSoundAmp;
    uint16_t i2sSoundRed;
} sAttr_I2s;

static void i2sTask_Loop(void const *argument);

const osThreadDef_t ps_DefI2s = {.name = "i2sTask",
                                 .pthread = i2sTask_Loop,
                                 .tpriority = osPriorityRealtime,
                                 .instances = 0,
                                 .stacksize = 128U};

static psRun runner_i2s;

void i2sTask_Init(void)
{
    runner_i2s = psRunNew(&ps_DefI2s, sizeof(sAttr_I2s));

    if (runner_i2s)
    {
        sAttr_I2s *atr = (sAttr_I2s *)pv_attr(runner_i2s);

        iTaskMsgQueue(&atr->i2sTxQueue, 4, sizeof(void *));
        iTaskMsgQueue(&atr->sysCmdQueue, 4, sizeof(uint16_t));

        atr->buff[0] = pvPortMalloc(sizeof(pcmBuffer_t));
        atr->buff[1] = pvPortMalloc(sizeof(pcmBuffer_t));

        if (!atr->buff[0] ||
            !atr->buff[1] ||
            !atr->i2sTxQueue ||
            !atr->sysCmdQueue)
        {
            goto fail;
        }

        memset(atr->buff[0], 0, sizeof(pcmBuffer_t));
        memset(atr->buff[1], 0, sizeof(pcmBuffer_t));

        atr->i2sSoundRed = 2;

        MX_I2S2_Init(16000U);

        xTaskNotifyGive(ps_thread(runner_i2s));

        return;

    fail:
        for (uint32_t ii = 0;
             ii < ARRAY_DIM(atr->buff);
             ii++)
        {
            free(atr->buff[ii]);
        }

        if (atr->i2sTxQueue)
        {
            osMessageDelete(atr->i2sTxQueue);
        }
        if (atr->sysCmdQueue)
        {
            osMessageDelete(atr->sysCmdQueue);
        }
    }
    vRunnerFree(runner_i2s);
}

static void i2sTask_Loop(void const *argument)
{
    sAttr_I2s *atr = (sAttr_I2s *)pv_attr(runner_i2s);

    sPcmReq *ps_pcm = NULL;
    uint16_t sysCmd = 0;

    for (;;)
    {
        xQueueReceive(atr->i2sTxQueue,
                      &ps_pcm,
                      (TickType_t)HAL_MAX_DELAY);
        xQueueReceive(atr->sysCmdQueue,
                      &sysCmd,
                      (TickType_t)0U);

        if (sysCmd)
        {
            switch (sysCmd)
            {
            case SYS_CMD_VOL_UP:
            {
                if (atr->i2sSoundRed)
                {
                    atr->i2sSoundRed--;
                }
                else if (atr->i2sSoundAmp < 4)
                {
                    atr->i2sSoundAmp++;
                }
                break;
            }
            case SYS_CMD_VOL_DOWN:
            {
                if (atr->i2sSoundAmp)
                {
                    atr->i2sSoundAmp--;
                }
                else if (atr->i2sSoundRed < 4)
                {
                    atr->i2sSoundRed++;
                }
                break;
            }
            default:
                break;
            };
        }

        sysCmd = SYS_CMD_NONE;

        if (!ps_pcm)
        {
            continue;
        }

        pcmBuffer_t *pcmBuffer = atr->buff[atr->bufId];

        if (ps_pcm->task && ps_pcm->u32_samples <= FRAME_SAMPLES_CNT)
        {
            memcpy(pcmBuffer->data, ps_pcm->pu16_data, ps_pcm->u32_samples * sizeof(int16_t));
            pcmBuffer->u32_samples = ps_pcm->u32_samples;

            if (atr->i2sSoundRed)
            {
                for (uint32_t ii = 0; ii < ps_pcm->u32_samples; ii++)
                {
                    pcmBuffer->data[ii] >>= atr->i2sSoundRed;
                }
            }

            if (atr->i2sSoundAmp)
            {
                for (uint32_t ii = 0; ii < ps_pcm->u32_samples; ii++)
                {
                    pcmBuffer->data[ii] <<= atr->i2sSoundAmp;
                }
            }

            pcmBuffer->pcmReqCounter++;
        }

        xTaskNotifyGive(ps_pcm->task);

        ps_pcm = NULL;

        if (pcmBuffer->pcmReqCounter)
        {
            ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);

            pcmBuffer->pcmReqCounter = 0;

            HD_I2S_TransmitDMA(pcmBuffer->data,
                               pcmBuffer->u32_samples);

            atr->bufId = (atr->bufId + 1) &
                         I2S_RUNNER_PCM_MSK;
            pcmBuffer = atr->buff[atr->bufId];
        }
    }
}

void vi2sTask_SendPacket(psPcmReq req, int16_t *data, uint32_t len)
{
    req->pu16_data = data;
    req->u32_samples = MIN(len, PCM_MAX_SAMPLES);
    req->task = xTaskGetCurrentTaskHandle();
    
    sAttr_I2s *atr = (sAttr_I2s *)pv_attr(runner_i2s);

    xQueueSend(atr->i2sTxQueue, &req, HAL_MAX_DELAY);
    ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);
}

void HD_I2S_TxCpltCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    vTaskNotifyGiveFromISR(ps_thread(runner_i2s),
                           &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

BaseType_t i32TaskI2s_SendCmd(uint16_t i2sCmd)
{
    sAttr_I2s *atr = (sAttr_I2s *)pv_attr(runner_i2s);
    return xQueueSend(atr->sysCmdQueue, &i2sCmd, 0);
}