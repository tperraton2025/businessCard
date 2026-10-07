#ifndef TASK_FLASH_H
#define TASK_FLASH_H

#include <stdint.h>
#include <task_helpers.h>

void flhTask_Init(void);

int32_t iExtFlashTask_Wdata(uint32_t u32Addr,
                            uint8_t *u8Data,
                            uint16_t u16Len);
int32_t iExtFlashTask_Rdata(uint32_t u32Addr,
                            uint8_t *u8Data,
                            uint16_t u16Len);

int32_t iExtFlashTask_Ready(void);

void vExtFlashTask_Req(eEnum e_enum,
                       uint8_t *pu8_buf,
                       uint32_t u32_add,
                       uint16_t u16_len);
void vExtFlashTask_OpenUSB(void);

int32_t iExtFlash_Rdata(uint32_t u32_addr,
                        uint8_t *u8_data,
                        uint16_t u16_len);
int32_t iExtFlash_Wdata(uint32_t u32_addr,
                        const uint8_t *u8_data,
                        uint16_t u16_len);
typedef struct sFlashIo
{
    uint8_t *pu8_buf;
    uint32_t u32_add;
    uint16_t u16_len;
    eEnum e_enum;
} sFlashIo;

#endif