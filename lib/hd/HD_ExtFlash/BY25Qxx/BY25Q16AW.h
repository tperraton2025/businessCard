#ifndef BY25Q16AW_H
#define BY25Q16AW_H

#include <HD_ExtFlash.h>
#include <quadspi.h>

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define BY25XX_DEF_ADDR (0U)
#define BY25XX_BUFF_LEN (256U)

#define BY25XX_CHIPID_LEN (2U)
#define BY25XX_STATUS_LEN (3U)
#define BY25XX_COMMAND_LEN (1)

#define BY25XX_SECTOR_SIZE (4096U)

typedef enum
{
    BY25_ID_MANUFACTURER = 0x68,
    BY25_ID_DEVICE = 0x14,
    BY25_ID_MAX
} HAL_BY25Qxx_Ids;

typedef enum
{
    BY25_CMD_PAGE_ERASE = 0x81,

    BY25_CMD_WRITE_DIS = 0x04,
    BY25_CMD_WRITE_EN = 0x06,

    BY25_CMD_PAGE_PROGRAM = 0x02,
    BY25_CMD_QUAD_PROGRAM = 0x32,
    
    BY25_CMD_READ_NORMAL = 0x03,
    BY25_CMD_READ_QUAD = 0x6b,

    BY25_CMD_READ_STAT_1 = 0x05,
    BY25_CMD_READ_STAT_2 = 0x35,
    BY25_CMD_READ_STAT_3 = 0x15,

    BY25_CMD_WRITE_STAT_1 = 0x01,
    BY25_CMD_WRITE_STAT_2 = 0x31,
    BY25_CMD_WRITE_STAT_3 = 0x11,

    BY25_CMD_READ_ID_1L = 0x90,
    BY25_CMD_READ_ID_4L = 0x94,
    BY25_CMD_READ_UID = 0x4b,

    BY25_CMD_EN_RST = 0x66,
    BY25_CMD_RST_DEV = 0x99,

    BY25_CMD_ERASE_SECT = 0x20,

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
    BY25_FLAG_SRP0,
    BY25_FLAG_SRP1,
    BY25_FLAG_QE,
    BY25_FLAG_SUS2,
    BY25_FLAG_LB1,
    BY25_FLAG_LB2,
    BY25_FLAG_LB3,
    BY25_FLAG_SUS1,
    BY25_FLAG_RST = 23U,
    BY25_FLAG_MAX
} HAL_BY25xx_FLAG;

/**
 * TODO: a better hal for qspi (adress size not handled)
 * TODO: functions to write status (QE namely)
 */

#endif
