#ifndef HD_EXT_FLASH_H
#define HD_EXT_FLASH_H

#include <stdint.h>
#include <stddef.h>

int32_t HD_FlashReset(void);
int32_t HD_FlashIdentify(void);

int32_t HD_FlashWriteEnabled(void);

int32_t HD_FlashDisableWrite(void);
int32_t HD_FlashEnableWrite(void);

int32_t HD_FlashWriteInProgress(void);
int32_t HD_FlashReadMem(uint32_t addr,
                        uint8_t *data,
                        uint32_t len);
int32_t HD_FlashWriteMem(uint32_t addr,
                         const uint8_t *data,
                         uint32_t len);

#endif