#ifndef HD_EXT_FLASH_H
#define HD_EXT_FLASH_H

#include <stdint.h>
#include <stddef.h>

int32_t HD_Flash_Reset(void);
int32_t HD_Flash_Identify(void);


int32_t HD_Flash_Wenabled(void);
int32_t HD_Flash_Wdisable(void);
int32_t HD_Flash_Wenable(void);

int32_t HD_Flash_Wip(void);
int32_t HD_Flash_Rdata(uint32_t addr,
                        uint8_t *data,
                        uint32_t len);
int32_t HD_Flash_Wdata(uint32_t addr,
                         const uint8_t *data,
                         uint32_t len);

#endif