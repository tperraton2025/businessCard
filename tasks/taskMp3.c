#include <helper.h>
#include <main.h>

#include <core_assert.h>
#include <stdio.h>
#include <taskGui.h>
#include <taskI2s.h>
#include <taskMp3.h>
#include <taskSys.h>

#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_STDIO
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION

#include <core_util.h>

#include <minimp3.h>
#include <rodata_files.h>

typedef struct mp3TaskRunner
{
    mp3dec_t mp3d;
    mp3dec_frame_info_t info;
    mp3d_sample_t *pcmBuffer;
    unsigned char *input_ptr;
    unsigned char *input_end;
    sPcmReq_h pcmRequest;
    osMessageQId sysCmdQueue;
    unsigned short sysCmd;
} mp3TaskRunner_t;

static mp3TaskRunner_h mp3RunnerHandle = NULL;

void vRunPostStackHighWaterMark(void);

mp3TaskRunner_h mp3TaskInit(void)
{
    mp3TaskRunner_h mp3Runner = NULL;

    mp3Runner = pvPortMalloc(sizeof(mp3TaskRunner_t));

    if (mp3Runner)
    {
        memset(mp3Runner, 0, sizeof(mp3TaskRunner_t));

        mp3dec_init(&mp3Runner->mp3d);
        mp3Runner->pcmRequest = sPcmRequest();
        GOTO_IF(!mp3Runner->pcmRequest, fail);

        osMessageQDef_t mqdef = {.queue_sz = 4, .item_sz = sizeof(unsigned short)};
        
        mp3Runner->sysCmdQueue = osMessageCreate(&mqdef, NULL);

        GOTO_IF(!mp3Runner->sysCmdQueue, fail);

        mp3RunnerHandle = mp3Runner;

        while (SYS_CMD_PAUSE_REPLAY != mp3Runner->sysCmd)
        {
            xQueueReceive(mp3Runner->sysCmdQueue, &mp3Runner->sysCmd, (TickType_t)HAL_MAX_DELAY);
        }

        vLog("MP3 play", eLOG_LEVEL_INFO, xTaskGetTickCount());
        mp3Runner->sysCmd = SYS_CMD_NONE;
    }
    return mp3Runner;

fail:
    if (mp3Runner->sysCmdQueue)
    {
        osMessageDelete(mp3Runner->sysCmdQueue);
    }
    vPortFree(mp3Runner->pcmRequest);
    vPortFree(mp3Runner);

    return mp3Runner;
}

void mp3TaskDest(mp3TaskRunner_h mp3Runner)
{
    vPortFree(mp3Runner->pcmRequest);
    vPortFree(mp3Runner);
}

void mp3TaskDecode(mp3TaskRunner_h mp3Runner, const unsigned char *mp3start, const unsigned char *mp3end)
{

    int mp3samplesCnt = 0;

    mp3Runner->input_ptr = (unsigned char *)mp3start;
    mp3Runner->input_end = (unsigned char *)mp3end;

    while (mp3Runner->input_ptr)

    {
        xQueueReceive(mp3Runner->sysCmdQueue, &mp3Runner->sysCmd, (TickType_t)0);

        mp3samplesCnt = mp3dec_decode_frame(&mp3Runner->mp3d,
                                            mp3Runner->input_ptr,
                                            mp3Runner->input_end - mp3Runner->input_ptr,
                                            psPcmReqGetData(mp3Runner->pcmRequest),
                                            &mp3Runner->info);
        mp3Runner->input_ptr += mp3Runner->info.frame_bytes;

        if (!mp3samplesCnt)
        {
            mp3Runner->input_ptr = NULL;
            vRunPostStackHighWaterMark();
        }
        else if (SYS_CMD_PAUSE_REPLAY == mp3Runner->sysCmd)
        {
            vLog("MP3 pause", eLOG_LEVEL_INFO, xTaskGetTickCount());
            xQueueReceive(mp3Runner->sysCmdQueue, &mp3Runner->sysCmd, (TickType_t)HAL_MAX_DELAY);
            vLog("MP3 resume", eLOG_LEVEL_INFO, xTaskGetTickCount());
            mp3Runner->sysCmd = SYS_CMD_NONE;
        }
        else
        {
            i2sSendPcmPacket(mp3Runner->pcmRequest, psPcmReqGetData(mp3Runner->pcmRequest), mp3samplesCnt);
        }
    }
}

BaseType_t mp3SendCmd(unsigned short sysCmd)
{
    if (mp3RunnerHandle)
        return xQueueSend(mp3RunnerHandle->sysCmdQueue, &sysCmd, 0);
    else
        return HAL_OK;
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
