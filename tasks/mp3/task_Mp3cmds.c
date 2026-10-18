#include <main.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <core_util.h>
#include <rodata_files.h>
#include <stdio.h>
#include <task_Mp3.h>
#include <task_i2s.h>

#include <ff.h>

#define MINIMP3_IMPLEMENTATION
#define MP3_FSTREAM_BYTES (4096U)
#include <minimp3.h>

void vMp3task_fopen(const char *fname)
{
    uint8_t *mp3_data = NULL;
    uint8_t *mp3_iptr = NULL;

    mp3dec_t mp3_dec;
    mp3dec_frame_info_t pmp3_info;
    FIL *mp3_file = malloc(sizeof(FIL));
    psPcmReq psPcm_req = psPcmRequest();

    assert(psPcm_req);
    assert(mp3_file);

    mp3dec_init(&mp3_dec);

    int32_t res = f_open(mp3_file, fname, FA_READ);

    if (FR_OK == res)
    {
        vLog(fname, eLOG_LEVEL_INFO, 0U);

        size_t mp3_buffer_size = mp3_file->obj.objsize;

        mp3_data = (uint8_t *)malloc(mp3_buffer_size);
        mp3_iptr = mp3_data;

        uint32_t mp3_load;
        uint32_t samples = 0;

        f_read(mp3_file, mp3_data, mp3_buffer_size, &mp3_load);

        while (mp3_iptr)
        {
            samples = mp3dec_decode_frame(&mp3_dec,
                                          mp3_iptr,
                                          mp3_load,
                                          pi16_pcm(psPcm_req),
                                          &pmp3_info);

            // memset(mp3_iptr, 0, mp3_info.frame_bytes);
            mp3_iptr += pmp3_info.frame_bytes;
            mp3_load -= MIN(pmp3_info.frame_bytes, mp3_load);

            if (!mp3_load)
            {
                mp3_iptr = NULL;
            }
            if (samples)
            {
                vi2sTask_SendPacket(psPcm_req,
                                    pi16_pcm(psPcm_req),
                                    samples);
            }
        }

        f_close(mp3_file);
    }
    else
    {
        vLog_Gen_strcat(fname, " not found", eLOG_LEVEL_ERROR, 0U);
    }

    vPcmRequestFree(psPcm_req);
    free(mp3_data);
    free(mp3_file);

    vRunPostLowestFreeHeap();
    vRunPostStackHighWaterMark("mp3");
}
