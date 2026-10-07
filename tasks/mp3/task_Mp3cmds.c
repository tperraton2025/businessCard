#include <main.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <stdio.h>
#include <taskGui.h>
#include <taskSys.h>
#include <task_Mp3.h>
#include <task_i2s.h>

#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_STDIO
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION

#include <core_util.h>

#include <minimp3.h>
#include <rodata_files.h>

#include "ff.h"

static FIL mp3_file;

void vMp3task_fopen(const char *fname)
{
    vLog(fname, eLOG_LEVEL_INFO, 0U);

    mp3dec_frame_info_t mp3_info;
    mp3dec_t *pmp3_dec = malloc(sizeof(mp3dec_t));

    mp3dec_init(pmp3_dec);
    psPcmReq psPcm_req = psPcmRequest();
    
    f_open(&mp3_file, fname, FA_READ);
    size_t objsize = mp3_file.obj.objsize;
    
    uint8_t *mp3_data = (uint8_t *)malloc(objsize);
    uint8_t *mp3_frame = mp3_data;
    unsigned int objread;

    f_read(&mp3_file, mp3_data, objsize, &objread);

    while (mp3_frame)
    {
        uint32_t samples = 0;

        samples = mp3dec_decode_frame(pmp3_dec,
                                      mp3_frame,
                                      objread,
                                      pi16_pcm(psPcm_req),
                                      &mp3_info);

        mp3_frame += mp3_info.frame_bytes;
        objread -= mp3_info.frame_bytes;

        if (!samples)
        {
            f_close(&mp3_file);

            free(pmp3_dec);
            free(mp3_data);
            vPcmFree(psPcm_req);
            
            mp3_data = NULL;
            mp3_frame = NULL;

            vRunPostStackHighWaterMark();
        }
        else
        {
            vi2sTask_SendPacket(psPcm_req,
                                pi16_pcm(psPcm_req),
                                samples);
        }
    }
}
