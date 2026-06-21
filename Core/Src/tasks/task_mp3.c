#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "main.h"
#include "task_mp3.h"
#include "task_i2s.h"
#include "task_sys.h"
#include "task.h"

#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_STDIO
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION

#include <minimp3.h>
#include <helpers.h>
#include <rodata_files.h>

typedef struct mp3TaskRunner
{
    mp3dec_t mp3d;
    mp3dec_frame_info_t info;
    mp3d_sample_t *pcmBuffer;
    uint8_t *input_ptr;
    uint8_t *input_end;
    pcmReq_h pcmRequest;
    osMessageQId sysCmdQueue;
} mp3TaskRunner_t;

static mp3TaskRunner_h mp3RunnerHandle = NULL;

mp3TaskRunner_h mp3TaskInit(void)
{
    mp3TaskRunner_h mp3Runner = NULL;

    mp3Runner = pvPortMalloc(sizeof(mp3TaskRunner_t));
    if (!mp3Runner)
        goto fail;
    memset(mp3Runner, 0, sizeof(mp3TaskRunner_t));

    mp3dec_init(&mp3Runner->mp3d);

    mp3Runner->pcmRequest = pcmRequest();

    if (!mp3Runner->pcmRequest)
        goto fail;

    osMessageQDef_t mqdef = {.queue_sz = 4, .item_sz = sizeof(uint16_t)};
    mp3Runner->sysCmdQueue = osMessageCreate(&mqdef, NULL);

    if (!mp3Runner->sysCmdQueue)
        goto fail;

    mp3RunnerHandle = mp3Runner;
    return mp3Runner;

fail:
    if (mp3Runner->sysCmdQueue)
        osMessageDelete(mp3Runner->sysCmdQueue);
    v_h_free(mp3Runner->pcmRequest);
    v_h_free(mp3Runner);
    return mp3Runner;
}

void mp3TaskDest(mp3TaskRunner_h mp3Runner)
{
    v_h_free(mp3Runner->pcmRequest);
    v_h_free(mp3Runner);
}

void mp3TaskDecode(mp3TaskRunner_h mp3Runner, const uint8_t *mp3start, const uint8_t *mp3end)
{
    uint16_t sysCmd = SYS_CMD_NONE;
    int mp3samplesCnt = 0;

    mp3Runner->input_ptr = (uint8_t *)mp3start;
    mp3Runner->input_end = (uint8_t *)mp3end;

    while (mp3Runner->input_ptr)
    {
        xQueueReceive(mp3Runner->sysCmdQueue, &sysCmd, (TickType_t)0);
        if (sysCmd)
        {
            switch (sysCmd)
            {
            case SYS_CMD_PAUSE_REPLAY:
                /** functions as a pause for MP3 player */
                xQueueReceive(mp3Runner->sysCmdQueue, &sysCmd, (TickType_t)HAL_MAX_DELAY);
                sysCmd = SYS_CMD_NONE;
                break;
            default:
                break;
            }
        }

        mp3samplesCnt = mp3dec_decode_frame(&mp3Runner->mp3d,
                                            mp3Runner->input_ptr,
                                            mp3Runner->input_end - mp3Runner->input_ptr,
                                            mp3Runner->pcmRequest->data,
                                            &mp3Runner->info);

        mp3Runner->input_ptr += mp3Runner->info.frame_bytes;

        if (!mp3samplesCnt)
            mp3Runner->input_ptr = NULL;
        else
        {
            i2sSendPcmPacket(mp3Runner->pcmRequest, mp3Runner->pcmRequest->data, mp3samplesCnt);
        }
    }
}

BaseType_t mp3SendCmd(uint16_t sysCmd)
{
    if(mp3RunnerHandle)
    return xQueueSend(mp3RunnerHandle->sysCmdQueue, &sysCmd, 0);
    else return HAL_OK;
}