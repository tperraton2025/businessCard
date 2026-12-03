
#include <main.h>

#include <stdint.h>
#include <taskSys.h>
#include <task_helpers.h>
#include <task_i2s.h>

#include <HD_I2S.h>

#include <core_util.h>
#include <string.h>
#include <core_assert.h>

#define I2S_MAX_BIT_SHIFT (4)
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

typedef struct sAttrI2s 
{
    osMessageQId i2sTxQueue;

    uint32_t bufId;
    pcmBuffer_t *buff[I2S_RUNNER_PCM_CNT];
    int16_t i2sSoundFac;
    int16_t i2sTransfers;
} sAttrI2s; 

static void i2sTask_Loop(void const *argument);

const osThreadDef_t ps_DefI2s = {.name = "i2sTask",
                                 .pthread = i2sTask_Loop,
                                 .tpriority = osPriorityAboveNormal,
                                 .instances = 0,
                                 .stacksize = 128U};

static psRun runner_i2s;

void i2sTask_Init(void)
{
    runner_i2s = psRunNew(&ps_DefI2s, sizeof(sAttrI2s)); 

    if (runner_i2s)
    {
        sAttrI2s *atr = (sAttrI2s *)pv_attr(runner_i2s); 

        iTaskMsgQueue(&atr->i2sTxQueue, 4, sizeof(void *));

        atr->buff[0] = pvPortMalloc(sizeof(pcmBuffer_t));
        atr->buff[1] = pvPortMalloc(sizeof(pcmBuffer_t));

        if (!atr->buff[0] ||
            !atr->buff[1] ||
            !atr->i2sTxQueue)
        {
            goto fail;
        }

        memset(atr->buff[0], 0, sizeof(pcmBuffer_t));
        memset(atr->buff[1], 0, sizeof(pcmBuffer_t));

        atr->i2sSoundFac = 1;

        MX_I2S2_Init(22000);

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
    }
    vRunnerFree(runner_i2s);
}

uint32_t i2sFactor(void)
{
    sAttrI2s *atr = (sAttrI2s *)pv_attr(runner_i2s); 
    if (atr->i2sSoundFac > 0)
    {
        return atr->i2sSoundFac;
    }
    return 1U;
}

uint32_t i2sDivide(void)
{
    sAttrI2s *atr = (sAttrI2s *)pv_attr(runner_i2s); 

    if (atr->i2sSoundFac > 0)
    {
        return (uint32_t)atr->i2sSoundFac / I2S_MAX_BIT_SHIFT;
    }
    return ((uint32_t)-atr->i2sSoundFac) / I2S_MAX_BIT_SHIFT;
}

uint32_t i2sPcmHandle(sTaskMsg *sTaskMsg)
{
    sAttrI2s *atr = (sAttrI2s *)pv_attr(runner_i2s); 
    sPcmReq *ps_pcm = (sPcmReq *)sTaskMsg->data;
    pcmBuffer_t *pcmBuffer = atr->buff[atr->bufId];

    if (ps_pcm->task && ps_pcm->u32_samples <= FRAME_SAMPLES_CNT)
    {
        memcpy(pcmBuffer->data, ps_pcm->pu16_data, ps_pcm->u32_samples * sizeof(int16_t));

        xTaskNotifyGive(ps_pcm->task);

        pcmBuffer->u32_samples = ps_pcm->u32_samples;
        uint32_t factor = i2sFactor();
        uint32_t divide = i2sDivide();
        if ((factor != 1) || divide)
        {
            for (uint32_t ii = 0; ii < ps_pcm->u32_samples; ii++)
            {
                pcmBuffer->data[ii] *= factor;
                pcmBuffer->data[ii] >>= divide;
            }
        }
        pcmBuffer->pcmReqCounter++;
    }

    ps_pcm = NULL;

    if (pcmBuffer->pcmReqCounter)
    {
        if (atr->i2sTransfers)
        {
            ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);
        }

        atr->i2sTransfers = 1;
        HD_I2S_TransmitDMA(pcmBuffer->data, pcmBuffer->u32_samples);

        pcmBuffer->pcmReqCounter = 0;
        atr->bufId = (atr->bufId + 1) & I2S_RUNNER_PCM_MSK;
        pcmBuffer = atr->buff[atr->bufId];
    }
}

static void i2sTask_Loop(void const *argument)
{
    sAttrI2s *atr = (sAttrI2s *)pv_attr(runner_i2s); 

    for (;;)
    {
        sTaskMsg sTaskMsg;
        iRunnerReceive(runner_i2s, &sTaskMsg, HAL_MAX_DELAY);

        switch (sTaskMsg.id)
        {
        case eTASK_CMD_VOL_UP:
        {
            atr->i2sSoundFac++;
            break;
        }
        case eTASK_CMD_VOL_DOWN:
        {
            atr->i2sSoundFac--;
            break;
        }
        case eTASK_MSG_PCM:
        {
            i2sPcmHandle(&sTaskMsg);
            break;
        }
        case eTASK_CMD_I2S_HZ:
        {
            MX_I2S2_Init((uint32_t)sTaskMsg.data);
            break;
        }
        default:
            break;
        };
    }
}

void vi2sTask_SendPacket(psPcmReq req, int16_t *data, uint32_t len)
{
    req->pu16_data = data;
    req->u32_samples = MIN(len, PCM_MAX_SAMPLES);
    req->task = xTaskGetCurrentTaskHandle();
    assert(iRunnerPost(runner_i2s, req, eTASK_MSG_PCM));
    ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);
}

void HD_I2S_TxCpltCallback(void)
{
    vTaskNotifyGiveFromISR(ps_thread(runner_i2s), NULL);
}

BaseType_t i32TaskI2s_SendCmd(uint16_t i2sCmd, void *data)
{
    assert(iRunnerPost(runner_i2s, data, i2sCmd));
    return pdPASS;
}