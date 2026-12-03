
#include <main.h>

#include <stdint.h>
#include <taskSys.h>
#include <task_helpers.h>
#include <task_i2s.h>

#include <HD_I2S.h>

#include <core_util.h>
#include <string.h>

#define FRAME_DURATION_IN_MS ((FRAME_SAMPLES_CNT * 1000U) / I2S_AUDIOFREQ_22K)

osThreadId i2sTaskHandle;

typedef struct sPcmReq
{
    int16_t *i16_data;
    size_t u32_samples;
    TaskHandle_t task;
} sPcmReq;

typedef struct pcmBuffer
{
    uint32_t pcmReqCounter;
    int16_t data[PCM_MAX_SAMPLES];
} pcmBuffer_t;

typedef struct sAttrI2s 
{
    osMessageQId i2sTxQueue;

    uint32_t bufId;
    pcmBuffer_t *buff[I2S_RUNNER_PCM_CNT];
    uint16_t i2sSoundAmp;
    uint16_t i2sSoundRed;
} sAttrI2s; 

psPcmReq psPcmRequest(void)
{
    psPcmReq psPcm = calloc(1, sizeof(struct sPcmReq));

    if (!psPcm)
    {
        return NULL;
    }

    psPcm->i16_data = calloc(1, FRAME_SAMPLES_CNT);

    if (!psPcm->i16_data)
    {
        free(psPcm);
    }

    psPcm->task = xTaskGetCurrentTaskHandle();
    psPcm->u32_samples = FRAME_SAMPLES_CNT;

    return psPcm;
}

void vPcmRequestFree(psPcmReq psPcmReq)
{
    if (psPcmReq)
    {
        vPortFree(psPcmReq->i16_data);
        vPortFree(psPcmReq);
    }
}

int16_t *pi16_pcm(psPcmReq req)
{
    return req->i16_data;
}

void v_Clearpcm(psPcmReq req)
{
    memset(req->i16_data, 0, req->u32_samples);
}
