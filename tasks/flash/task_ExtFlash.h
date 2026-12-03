#ifndef TASK_FLASH_H
#define TASK_FLASH_H

#include <app_fatfs.h>
#include <ff_help.h>
#include <stdint.h>
#include <task_helpers.h>

#define TEST_STRING_LEN (256)

#define TASK_NOTIFY_EJECT (0x00000001)
#define TASK_NOTIFY_QSPIR (0x00000002)
#define TASK_NOTIFY_QSPIW (0x00000004)

void flashTask_Init(void);

void vtask_ExtFlashEject(void);

int32_t iTaskFlash_Rdata(uint32_t u32_addr,
                        uint8_t *u8_data,
                        uint16_t u16_len);
int32_t iTaskFlash_Wdata(uint32_t u32_addr,
                        const uint8_t *u8_data,
                        uint16_t u16_len);

int32_t iTaskFlash_Rdata_DMA(uint32_t u32_addr,
                            uint8_t *u8_data,
                            uint16_t u16_len);
int32_t iTaskFlash_Wdata_DMA(uint32_t u32_addr,
                            const uint8_t *u8_data,
                            uint16_t u16_len);
int32_t iTaskFlash_Wait(void);

int32_t iTaskFlash_Init(void);
int32_t iTaskFlashTask_EnableWrite(void);

void vAwaitFlashReady();


typedef struct sAttrFlash
{
    osSemaphoreId startSem;

    FATFS *fs;

} sAttrFlash;
#endif