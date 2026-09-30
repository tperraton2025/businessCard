#ifndef TASK_FLASH_H
#define TASK_FLASH_H

#include <stdint.h>

void vExtFlashTask_Init(void);

int32_t i32ExtFlashTask_Rdata(uint8_t lun,
                              uint8_t *buf,
                              uint32_t blk_addr,
                              uint16_t blk_len);
int32_t i32ExtFlashTask_Wdata(uint8_t lun,
                              uint8_t *buf,
                              uint32_t blk_addr,
                              uint16_t blk_len);
                              
int32_t i32ExtFlashTask_Wdata(uint8_t lun,
                              uint8_t *buf,
                              uint32_t blk_addr,
                              uint16_t blk_len);


#endif