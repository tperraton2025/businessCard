#ifndef TASK_I2S_H
#define TASK_I2S_H

#include <stdint.h>

#define I2S_RUNNER_PCM_MAX (4)
#define I2S_RUNNER_PCM_CNT (2)
#define I2S_RUNNER_PCM_MSK (I2S_RUNNER_PCM_CNT - 1)

#define PCM_MAX_SAMPLES (1152)
#define FRAME_SAMPLES_CNT (PCM_MAX_SAMPLES * sizeof(int16_t))

typedef struct sPcmReq *psPcmReq;

psPcmReq sPcmRequest(void);

void i2sTask_Init(void);

void vi2sTask_SendPacket(struct sPcmReq *ps_req,
                         int16_t *i16_data,
                         uint32_t u32_len);

int16_t *pi16_PcmData(psPcmReq req);

BaseType_t u32_TaskI2s_SendCmd(uint16_t u16_cmd); 

#endif