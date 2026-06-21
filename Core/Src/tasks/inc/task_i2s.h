#ifndef TASK_I2S_H
#define TASK_I2S_H

#define I2S_RUNNER_PCM_MAX (4)
#define I2S_RUNNER_PCM_CNT (2)
#define I2S_RUNNER_PCM_MSK (I2S_RUNNER_PCM_CNT - 1)

#define PCM_MAX_SAMPLES (1152)
#define PCM_BUFFER_SIZE_IN_BYTES (PCM_MAX_SAMPLES * sizeof(short int))
#define PCM_BUFFER_SAMPLES_CNT (PCM_MAX_SAMPLES)
 
typedef struct pcmReq
{
    int16_t *data;
    size_t len;
    TaskHandle_t task;
} pcmReq_t;

typedef pcmReq_t *pcmReq_h;
pcmReq_h pcmRequest(void);

HAL_StatusTypeDef i2sTaskInit(void);

void i2sTaskPcmLoop(void);
void i2sTaskDest(void);

void i2sSendPcmPacket(pcmReq_h pcmReqHandle, int16_t *data, size_t len);


BaseType_t i2sSendCmd(uint16_t sysCmd);

#endif