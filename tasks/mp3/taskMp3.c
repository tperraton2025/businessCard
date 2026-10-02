#include <task_helpers.h>
#include <main.h>

#include <core_assert.h>
#include <stdio.h>
#include <taskGui.h>
#include <taskMp3.h>
#include <taskSys.h>
#include <task_i2s.h>

#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_STDIO
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION

#include <core_util.h>

#include <minimp3.h>
#include <rodata_files.h>

typedef struct
{
    mp3dec_t mp3d;
    mp3dec_frame_info_t info;

    mp3d_sample_t *pcmBuffer;
    uint8_t *input_ptr;
    uint8_t *input_end;

    psPcmReq pcmRequest;
    osMessageQId sysCmdQueue;
    uint16_t sysCmd;
} sAttrMp3Dec;

void mp3Task_Loop(const void *);

const osThreadDef_t ps_DefMp3 = {.name = __FILE__,
                                 .pthread = mp3Task_Loop,
                                 .tpriority = osPriorityNormal,
                                 .instances = 0,
                                 .stacksize = 5120U};
static psRun runner_mp3;

void mp3Task_Init(void)
{
    runner_mp3 = psRunNew(&ps_DefMp3, sizeof(sAttrMp3Dec));

    sAttrMp3Dec *atr = (sAttrMp3Dec *)pv_attr(runner_mp3);

    if (atr)
    {
        memset(atr, 0, sizeof(sAttrMp3Dec));

        mp3dec_init(&atr->mp3d);
        atr->pcmRequest = sPcmRequest();
        if (atr->pcmRequest)
        {
            osMessageQDef_t mqdef = {.queue_sz = 4, .item_sz = sizeof(uint16_t)};

            atr->sysCmdQueue = osMessageCreate(&mqdef, NULL);
            return;
        }
    }

    if (atr->sysCmdQueue)
    {
        osMessageDelete(atr->sysCmdQueue);
    }
    vPortFree(atr->pcmRequest);
    vPortFree(atr);
}

void mp3Task_Loop(const void *arg)
{
    sAttrMp3Dec *atr = (sAttrMp3Dec *)pv_attr(runner_mp3);

    while (SYS_CMD_PAUSE_REPLAY != atr->sysCmd)
    {
        xQueueReceive(atr->sysCmdQueue, &atr->sysCmd, (TickType_t)HAL_MAX_DELAY);
    }

    vLog("MP3 play", eLOG_LEVEL_INFO, xTaskGetTickCount());

    atr->sysCmd = SYS_CMD_NONE;

    for (;;)
    {
        int32_t samples = 0;
        atr->input_ptr = (uint8_t *)torgue;
        atr->input_end = (uint8_t *)(torgue + sizeof(torgue));

        while (atr->input_ptr)
        {
            xQueueReceive(atr->sysCmdQueue, &atr->sysCmd, (TickType_t)0);

            samples = mp3dec_decode_frame(&atr->mp3d,
                                          atr->input_ptr,
                                          atr->input_end - atr->input_ptr,
                                          pi16_PcmData(atr->pcmRequest),
                                          &atr->info);
            atr->input_ptr += atr->info.frame_bytes;

            if (!samples)
            {
                atr->input_ptr = NULL;
                vRunPostStackHighWaterMark();
            }

            else if (SYS_CMD_PAUSE_REPLAY == atr->sysCmd)
            {
                vLog("MP3 pause", eLOG_LEVEL_INFO, xTaskGetTickCount());
                xQueueReceive(atr->sysCmdQueue,
                              &atr->sysCmd,
                              (TickType_t)HAL_MAX_DELAY);

                vLog("MP3 resume", eLOG_LEVEL_INFO, xTaskGetTickCount());
                atr->sysCmd = SYS_CMD_NONE;
            }
            else
            {
                vi2sTask_SendPacket(atr->pcmRequest,
                                    pi16_PcmData(atr->pcmRequest),
                                    samples);
            }
        }
    }
}

BaseType_t u32_TaskMp3_SendCmd(uint16_t sysCmd)
{
    if (ps_thread(runner_mp3))
    {
        return xQueueSend(((sAttrMp3Dec *)pv_attr(runner_mp3))->sysCmdQueue,
                          &sysCmd, 0);
    }
    else
    {
        return HAL_OK;
    }
}

#define WATERMARK_DFT "max task name len 0123456"
#define WATERMARK_FMT "%s : stack %lu"

char pcWaterMarkLog[] = WATERMARK_DFT;

void vRunPostStackHighWaterMark(void)
{
    int len = sprintf(pcWaterMarkLog,
                      WATERMARK_FMT,
                      pcTaskGetName(NULL),
                      uxTaskGetStackHighWaterMark(NULL));
    assert(len < sizeof(pcWaterMarkLog));
    vLog(pcWaterMarkLog, eLOG_LEVEL_INFO, 0);
}
