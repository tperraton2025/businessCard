
#include <helper.h>
#include <main.h>
#include <taskI2s.h>
#include <taskSys.h>

#include <HD_I2S.h> 

#include <core_util.h>
#include <string.h>

#define PCM_FRAME_DURATION_IN_MS ((PCM_BUFFER_SAMPLES_CNT * 1000U) / I2S_AUDIOFREQ_22K)
#define PCM_WAIT_DURATION_IN_MS ((PCM_FRAME_DURATION_IN_MS >> 1))

osThreadId i2sTaskHandle;

typedef struct sPcmReq
{
    int16_t *data;
    size_t len;
    TaskHandle_t task;
} sPcmReq;

typedef struct pcmBuffer
{
    unsigned int pcmReqCounter;
    int16_t data[PCM_BUFFER_SAMPLES_CNT];
} pcmBuffer_t;

typedef struct i2sTaskRunner
{
    osMessageQId i2sTxQueue;
    osMessageQId sysCmdQueue;

    unsigned int bufId;
    pcmBuffer_t *buff[I2S_RUNNER_PCM_CNT];
    uint16_t i2sSoundAmp;
    uint16_t i2sSoundRed;
} i2sTaskRunner_t;

typedef i2sTaskRunner_t *i2sTaskRunner_h;

static i2sTaskRunner_h runnerI2s = NULL;

HAL_StatusTypeDef i2sTaskInit(void)
{
    if (runnerI2s)
    {
        return HAL_ERROR;
    }

    runnerI2s = pvPortMalloc(sizeof(i2sTaskRunner_t));

    if (!runnerI2s)
    {
        goto fail;
    }

    memset(runnerI2s, 0, sizeof(i2sTaskRunner_t));

    iTaskMsgQueue(&runnerI2s->i2sTxQueue, 4, sizeof(void *));
    iTaskMsgQueue(&runnerI2s->sysCmdQueue, 4, sizeof(uint16_t));

    runnerI2s->buff[0] = pvPortMalloc(sizeof(pcmBuffer_t));
    runnerI2s->buff[1] = pvPortMalloc(sizeof(pcmBuffer_t));

    if (!runnerI2s->buff[0] ||
        !runnerI2s->buff[1] ||
        !runnerI2s->i2sTxQueue ||
        !runnerI2s->sysCmdQueue)
    {
        goto fail;
    }

    memset(runnerI2s->buff[0], 0, sizeof(pcmBuffer_t));
    memset(runnerI2s->buff[1], 0, sizeof(pcmBuffer_t));

    runnerI2s->i2sSoundRed = 2;

    xTaskNotifyGive(i2sTaskHandle);

    return HAL_OK;

fail:
    if (runnerI2s)
    {
        for (unsigned int ii = 0; ii < ARRAY_DIM(runnerI2s->buff); ii++)
        {
            free(runnerI2s->buff[ii]);
        }

        if (runnerI2s->i2sTxQueue)
        {
            osMessageDelete(runnerI2s->i2sTxQueue);
        }
        if (runnerI2s->sysCmdQueue)
        {
            osMessageDelete(runnerI2s->sysCmdQueue);
        }
        free(runnerI2s);
    }
    return HAL_ERROR;
}

void i2sTaskPcmLoop(void)
{
    sPcmReq *pcmPacket = NULL;
    uint16_t sysCmd = 0;

    for (;;)
    {
        xQueueReceive(runnerI2s->i2sTxQueue, &pcmPacket, (TickType_t)HAL_MAX_DELAY);
        xQueueReceive(runnerI2s->sysCmdQueue, &sysCmd, (TickType_t)0U);

        if (sysCmd)
        {
            switch (sysCmd)
            {
            case SYS_CMD_VOL_UP:
                if (runnerI2s->i2sSoundRed)
                {
                    runnerI2s->i2sSoundRed--;
                }
                else if (runnerI2s->i2sSoundAmp < 4)
                {
                    runnerI2s->i2sSoundAmp++;
                }
                break;
            case SYS_CMD_VOL_DOWN:
                if (runnerI2s->i2sSoundAmp)
                {
                    runnerI2s->i2sSoundAmp--;
                }
                else if (runnerI2s->i2sSoundRed < 4)
                {
                    runnerI2s->i2sSoundRed++;
                }
                break;
            default:
                break;
            };
        }

        sysCmd = SYS_CMD_NONE;

        if (!pcmPacket)
        {
            continue;
        }

        pcmBuffer_t *pcmBuffer = runnerI2s->buff[runnerI2s->bufId];

        if (pcmPacket->task && pcmPacket->len <= PCM_BUFFER_SAMPLES_CNT)
        {
            memcpy(pcmBuffer->data, pcmPacket->data, pcmPacket->len * sizeof(int16_t));

            if (runnerI2s->i2sSoundRed)
            {
                for (unsigned int ii = 0; ii < pcmPacket->len; ii++)
                {
                    pcmBuffer->data[ii] >>= runnerI2s->i2sSoundRed;
                }
            }

            if (runnerI2s->i2sSoundAmp)
            {
                for (unsigned int ii = 0; ii < pcmPacket->len; ii++)
                {
                    pcmBuffer->data[ii] <<= runnerI2s->i2sSoundAmp;
                }
            }

            pcmBuffer->pcmReqCounter++;
            xTaskNotifyGive(pcmPacket->task);
        }

        pcmPacket = NULL;

        if (pcmBuffer->pcmReqCounter)
        {
            ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);

            pcmBuffer->pcmReqCounter = 0;

            HD_I2S_TransmitDMA(pcmBuffer->data,
                               PCM_BUFFER_SAMPLES_CNT);

            runnerI2s->bufId = (runnerI2s->bufId + 1) &
                               I2S_RUNNER_PCM_MSK;
            pcmBuffer = runnerI2s->buff[runnerI2s->bufId];
        }
    }
}

void i2sSendPcmPacket(struct sPcmReq *req, int16_t *data, unsigned int len)
{
    req->data = data;
    req->len = len;

    xQueueSend(runnerI2s->i2sTxQueue, &req, HAL_MAX_DELAY);
    ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);
}

struct sPcmReq *sPcmRequest(void)
{
    struct sPcmReq *pcmRequestHandle = pvPortMalloc(sizeof(struct sPcmReq));
    if (!pcmRequestHandle)
    {
        return NULL;
    }

    pcmRequestHandle->task = xTaskGetCurrentTaskHandle();
    pcmRequestHandle->data = pvPortMalloc(PCM_BUFFER_SIZE_IN_BYTES);
    pcmRequestHandle->len = PCM_BUFFER_SIZE_IN_BYTES;
    return pcmRequestHandle;
}

BaseType_t i2sSendCmd(uint16_t i2sCmd)
{
    return xQueueSend(runnerI2s->sysCmdQueue, &i2sCmd, 0);
}

int16_t *psPcmReqGetData(sPcmReq_h req)
{
    return req->data;
}

void HD_I2S_TxCpltCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(i2sTaskHandle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}