#ifndef HD_EXT_FLASH_H
#define HD_EXT_FLASH_H

#include <stddef.h>
#include <stdint.h>

#define ENABLE_QUAD_SPI (1)

uint8_t *HD_Flash_Buffer(void);
uint32_t HD_Flash_BufferLen(void);
uint32_t HD_Flash_SectorSize(void);
void HD_Flash_LogForbiddenAdress(uint32_t addr);
int32_t HD_Flash_CheckRead(uint32_t u32_addr, const uint8_t*buffer);
int32_t HD_Flash_WaitEraseCplt(uint32_t u32_addr);

int32_t HD_Flash_Reset(void);
int32_t HD_Flash_Init(void);

int32_t HD_Flash_WEn(void);
int32_t HD_Flash_WDis(void); 
int32_t HD_Flash_QuEn(void);
int32_t HD_Flash_WpEn(void);
int32_t HD_Flash_WpDis(void);
int32_t HD_Flash_Wip(void);

int32_t HD_Flash_Rdata(uint32_t addr, uint8_t *data, uint32_t len);
int32_t HD_Flash_Wdata(uint32_t addr, const uint8_t *data, uint32_t len);
int32_t HD_Flash_Rdata_DMA(uint32_t addr, uint8_t *data, uint32_t len);
int32_t HD_Flash_Wdata_DMA(uint32_t addr, const uint8_t *data, uint32_t len);
int32_t HD_Flash_Ready(void);
int32_t HD_Flash_EraseSector(uint32_t addr);
#endif