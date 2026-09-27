#ifndef BY25Q16AW_H
#define BY25Q16AW_H

#include <main.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>

#include <quadspi.h>
#include <stm32g4xx_hal_qspi.h>

typedef enum
{
    BY25_ID_MANUFACTURER = 0x68,
    BY25_ID_DEVICE = 0x14,
    BY25_ID_MAX
} HAL_BY25Qxx_Ids;


typedef enum
{
    BY25_CMD_PAGE_PROGRAM = 0x02,
    BY25_CMD_READ_NORMAL = 0x03,
    BY25_CMD_PAGE_ERASE = 0x81,
    BY25_CMD_RD_STAT_1 = 0x05,
    BY25_CMD_WR_DIS = 0x04,
    BY25_CMD_WR_EN = 0x06,
    BY25_CMD_RD_STAT_3 = 0x15,
    BY25_CMD_RD_STAT_2 = 0x35,
    BY25_CMD_RD_ID = 0x90,
    BY25_CMD_RD_UID = 0x4b,
    BY25_CMD_EN_RST = 0x66,
    BY25_CMD_RST_DEV = 0x99,
    BY25_CMD_MAX
} HAL_BY25Qxx_cmds;


typedef enum
{
    BY25_FLAG_WIP = 0U,
    BY25_FLAG_WEL,
    BY25_FLAG_BP0,
    BY25_FLAG_BP1,
    BY25_FLAG_BP2,
    BY25_FLAG_BP3,
    BY25_FLAG_BP4,
    BY25_FLAG_SUS2 = 10,
    BY25_FLAG_MAX
} HAL_BY25xx_FLAG;

typedef enum
{
    BY25_STATUS_OK = 0U,
    BY25_STATUS_BUSY,
    BY25_STATUS_ERROR,
    BY25_STATUS_MAX
} HAL_BY25xx_STATUS;

typedef struct BY25xx_Handle *BY25xx_Handle_h;
extern BY25xx_Handle_h BY25xx_h;

int by25qxxWrite(BY25xx_Handle_h flash_h, unsigned int addr, size_t len, unsigned char *data);
int by25qxxRead(BY25xx_Handle_h flash_h, unsigned int addr, size_t len, unsigned char *data);
int by25qxxReadStatus(BY25xx_Handle_h flash_h);
int by25qxxIdentify(BY25xx_Handle_h flash_h);
int by25qxxIsBusy(BY25xx_Handle_h flash_h);

#endif
