#include <main.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <core_util.h>
#include <ff_help.h>
#include <rodata_files.h>
#include <stdio.h>
#include <task_i2s.h>

#define MINIMP3_IMPLEMENTATION
#define MINIMP3_FILE_WINDOW (4096)
#include <minimp3.h>

static uint8_t *f_scroll(FIL *file, uint8_t *dst, uint8_t *src, uint32_t *br)
{
    uint32_t btm = ((uint32_t)_MAX_SS) - ((uint32_t)src - (uint32_t)dst);
    if (btm > 0)
    {
        assert(btm < _MAX_SS);
        assert(src - dst < _MAX_SS);

        memmove(dst, src, btm);
        f_read(file, dst + btm, src - dst, br);
        *br += btm;
        return dst;
    }
    if (f_eof(file))
    {
        return NULL;
    }
    return NULL;
}

void vMp3task_fopen(const char *fname)
{
    uint32_t mp3SamRate = 0;
    mp3dec_t mp3Dec;
    mp3dec_frame_info_t mp3Info;

    uint8_t *mp3Data = NULL, *mp3Ptr = NULL;
    uint32_t samples = 0U, mp3Len = 0U;

    FIL *mp3File = calloc(1, sizeof(FIL));
    FRESULT ret = f_open(mp3File, fname, FA_READ);

    vLog_Gen_strcat("MP3 task: opening ", fname, eLOG_LEVEL_INFO, 0U);
    if (ret)
    {
        vLog_Gen_strcat("error ", fr_str(ret), eLOG_LEVEL_ERROR, 0U);
        goto noFile;
    }

    mp3Data = calloc(1, MINIMP3_FILE_WINDOW);
    f_read(mp3File, mp3Data, MINIMP3_FILE_WINDOW, &mp3Len);

    psPcmReq psPcmReq = psPcmRequest();
    assert(psPcmReq);

    mp3dec_init(&mp3Dec);
    vLog(fname, eLOG_LEVEL_INFO, 0U);

    mp3Ptr = mp3Data;
    do
    {
        samples = mp3dec_decode_frame(&mp3Dec,
                                      mp3Ptr,
                                      mp3Len,
                                      pi16_pcm(psPcmReq),
                                      &mp3Info);

        if (mp3SamRate != mp3Info.hz >> 1)
        {
            mp3SamRate = mp3Info.hz >> 1;
            i32TaskI2s_SendCmd(eTASK_CMD_I2S_HZ, (void *)mp3SamRate);
        }

        mp3Ptr += mp3Info.frame_bytes;
        mp3Len -= MIN(mp3Info.frame_bytes, mp3Len);

        if (mp3Ptr - mp3Data > 0x1000 >> 1)
        {
            mp3Data = f_scroll(mp3File, mp3Data, mp3Ptr, &mp3Len);
            mp3Ptr = mp3Data;
        }

        if (samples)
        {
            vi2sTask_SendPacket(psPcmReq,
                                pi16_pcm(psPcmReq),
                                samples);
        }

    } while (mp3Data && mp3Len);

    f_close(mp3File);
    free(mp3Data);
    vPcmRequestFree(psPcmReq);

noFile:
    vRunPostLowestFreeHeap();
    vRunPostStackHighWaterMark("mp3");
    free(mp3File);
}
