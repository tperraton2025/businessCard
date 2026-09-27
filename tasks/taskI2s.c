
#include <main.h>
#include <helper.h> 
#include <taskI2s.h>
#include <taskSys.h>

#include <i2s.h>

#include <stm32g4xx_hal_i2s.h>

#include <core_util.h>
#include <string.h>

#define PCM_FRAME_DURATION_IN_MS ((PCM_BUFFER_SAMPLES_CNT * 1000U) / I2S_AUDIOFREQ_22K)
#define PCM_WAIT_DURATION_IN_MS ((PCM_FRAME_DURATION_IN_MS >> 1))

osThreadId i2sTaskHandle;

typedef struct sPcmReq
{
    short *data;
    size_t len;
    TaskHandle_t task;
} sPcmReq;

typedef struct pcmBuffer
{
    unsigned int pcmReqCounter;
    short data[PCM_BUFFER_SAMPLES_CNT];
} pcmBuffer_t;

typedef struct i2sTaskRunner
{
    osMessageQId i2sTxQueue;
    osMessageQId sysCmdQueue;

    unsigned int pcmBufferIndex;
    pcmBuffer_t *pcmBuffers[I2S_RUNNER_PCM_CNT];
    unsigned short i2sSoundAmp;
    unsigned short i2sSoundRed;
} i2sTaskRunner_t;

typedef i2sTaskRunner_t *i2sTaskRunner_h;

static i2sTaskRunner_h i2sRunner = NULL;

HAL_StatusTypeDef i2sTaskInit(void)
{
    if (i2sRunner)
    {
        return HAL_ERROR;
    }

    i2sRunner = pvPortMalloc(sizeof(i2sTaskRunner_t));

    if (!i2sRunner)
    {
        goto fail;
    }

    memset(i2sRunner, 0, sizeof(i2sTaskRunner_t));

    iTaskMsgQueue(&i2sRunner->i2sTxQueue, 4, sizeof(void *));
    iTaskMsgQueue(&i2sRunner->sysCmdQueue, 4, sizeof(unsigned short));

    i2sRunner->pcmBuffers[0] = pvPortMalloc(sizeof(pcmBuffer_t));
    i2sRunner->pcmBuffers[1] = pvPortMalloc(sizeof(pcmBuffer_t));

    if (!i2sRunner->pcmBuffers[0] ||
        !i2sRunner->pcmBuffers[1] ||
        !i2sRunner->i2sTxQueue ||
        !i2sRunner->sysCmdQueue)
    {
        goto fail;
    }

    memset(i2sRunner->pcmBuffers[0], 0, sizeof(pcmBuffer_t));
    memset(i2sRunner->pcmBuffers[1], 0, sizeof(pcmBuffer_t));

    i2sRunner->i2sSoundRed = 2;

    xTaskNotifyGive(i2sTaskHandle);

    return HAL_OK;

fail:
    if (i2sRunner)
    {
        for (unsigned int ii = 0; ii < ARRAY_DIM(i2sRunner->pcmBuffers); ii++)
        {
            free(i2sRunner->pcmBuffers[ii]);
        }

        if (i2sRunner->i2sTxQueue)
        {
            osMessageDelete(i2sRunner->i2sTxQueue);
        }
        if (i2sRunner->sysCmdQueue)
        {
            osMessageDelete(i2sRunner->sysCmdQueue);
        }
        free(i2sRunner);
    }
    return HAL_ERROR;
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    vTaskNotifyGiveFromISR(i2sTaskHandle, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void i2sTaskPcmLoop(void)
{
    sPcmReq *pcmPacket = NULL;
    unsigned short sysCmd = 0;

    for (;;)
    {
        xQueueReceive(i2sRunner->i2sTxQueue, &pcmPacket, (TickType_t)HAL_MAX_DELAY);
        xQueueReceive(i2sRunner->sysCmdQueue, &sysCmd, (TickType_t)0U);

        if (sysCmd)
        {
            switch (sysCmd)
            {
            case SYS_CMD_VOL_UP:
                if (i2sRunner->i2sSoundRed)
                {
                    i2sRunner->i2sSoundRed--;
                }
                else if (i2sRunner->i2sSoundAmp < 4)
                {
                    i2sRunner->i2sSoundAmp++;
                }
                break;
            case SYS_CMD_VOL_DOWN:
                if (i2sRunner->i2sSoundAmp)
                {
                    i2sRunner->i2sSoundAmp--;
                }
                else if (i2sRunner->i2sSoundRed < 4)
                {
                    i2sRunner->i2sSoundRed++;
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

        if (pcmPacket->task && pcmPacket->len <= PCM_BUFFER_SAMPLES_CNT)
        {
            memcpy(i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->data, pcmPacket->data, pcmPacket->len * sizeof(short));

            if (i2sRunner->i2sSoundRed)
            {
                for (unsigned int ii = 0; ii < pcmPacket->len; ii++)
                {
                    i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->data[ii] >>= i2sRunner->i2sSoundRed;
                }
            }

            if (i2sRunner->i2sSoundAmp)
            {
                for (unsigned int ii = 0; ii < pcmPacket->len; ii++)
                {
                    i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->data[ii] <<= i2sRunner->i2sSoundAmp;
                }
            }

            i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->pcmReqCounter++;
            xTaskNotifyGive(pcmPacket->task);
        }

        pcmPacket = NULL;

        if (i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->pcmReqCounter)
        {
            ulTaskNotifyTake(pdTRUE, (TickType_t)HAL_MAX_DELAY);
            i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->pcmReqCounter = 0;
            HAL_I2S_Transmit_DMA(&hi2s2, (unsigned short *)i2sRunner->pcmBuffers[i2sRunner->pcmBufferIndex]->data, PCM_BUFFER_SAMPLES_CNT);
            i2sRunner->pcmBufferIndex = (i2sRunner->pcmBufferIndex + 1) & I2S_RUNNER_PCM_MSK;
        }
    }
}

void i2sSendPcmPacket(struct sPcmReq *req, short *data, unsigned int len)
{
    req->data = data;
    req->len = len;

    xQueueSend(i2sRunner->i2sTxQueue, &req, HAL_MAX_DELAY);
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

BaseType_t i2sSendCmd(unsigned short i2sCmd)
{
    return xQueueSend(i2sRunner->sysCmdQueue, &i2sCmd, 0);
}

short *psPcmReqGetData(sPcmReq_h req)
{
    return req->data;
}