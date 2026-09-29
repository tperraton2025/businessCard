#include <main.h>
#include "BY25Q16AW.h"
#include <HD_ExtFlash.h>

#include <core_util.h>
#include <stdint.h>
#include <string.h>


static uint8_t auc_qspi1_data[BY25XX_BUFF_LEN] = {0};

int32_t HD_FlashIdentify(void)
{
    memset(auc_qspi1_data, 0, 2);

    MX_QSPI_1LSetup(BY25_CMD_READ_ID_1L,
                    BY25XX_DEF_ADDR,
                    QSPI_ADDRESS_1_LINE,
                    BY25XX_CHIPID_LEN);

    MX_QSPI_Receive(auc_qspi1_data);

    uint8_t deviceId = auc_qspi1_data[0];
    uint8_t manufacturerId = auc_qspi1_data[1];

    return ((manufacturerId != BY25_ID_MANUFACTURER) ||
            (deviceId != BY25_ID_DEVICE));
}

int32_t HD_FlashIssueCommand(HAL_BY25Qxx_cmds cmd)
{
    auc_qspi1_data[0] = cmd;

    MX_QSPI_SetupRawBytes(BY25XX_COMMAND_LEN);

    return MX_QSPI_Transmit(auc_qspi1_data);
}

int32_t HD_FlashReset(void)
{
    HD_FlashIssueCommand(BY25_CMD_EN_RST);
    HD_FlashIssueCommand(BY25_CMD_RST_DEV);
    return 0;
}

int32_t HD_FlashDisableWrite(void)
{
    return HD_FlashIssueCommand(BY25_CMD_WRITE_DIS);
}

int32_t HD_FlashEnableWrite(void)
{
    return HD_FlashIssueCommand(BY25_CMD_WRITE_EN);
}

static uint8_t HD_FlashReadStatusByte(HAL_BY25Qxx_cmds status)
{
    memset(auc_qspi1_data, 0, sizeof(auc_qspi1_data));

    MX_QSPI_1LSetup(status,
                    BY25XX_DEF_ADDR,
                    QSPI_ADDRESS_NONE,
                    BY25XX_STATUS_LEN);
    MX_QSPI_Receive(auc_qspi1_data);

    return auc_qspi1_data[0];
}

int32_t HD_FlashGetStatus(uint32_t *status)
{
    *status = HD_FlashReadStatusByte(BY25_CMD_READ_STAT_3) << 16U |
              HD_FlashReadStatusByte(BY25_CMD_READ_STAT_2) << 8U |
              HD_FlashReadStatusByte(BY25_CMD_READ_STAT_1);
    return 0;
}

int32_t HD_FlashWriteEnabled(void)
{
    uint32_t status = 0;
    HD_FlashGetStatus(&status);
    return (status & (1 << BY25_FLAG_WEL));
}

int32_t HD_FlashWriteInProgress(void)
{
    uint32_t status = 0;
    HD_FlashGetStatus(&status);
    return (status & (1 << BY25_FLAG_WIP));
}

int32_t HD_FlashReadMem(uint32_t addr,
                        uint8_t *data,
                        uint32_t len)
{
    int32_t ret = MX_QSPI_1LSetup(BY25_CMD_READ_NORMAL,
                                  addr,
                                  QSPI_ADDRESS_1_LINE,
                                  len);

    if (!ret)
    {
        ret = MX_QSPI_Receive_DMA(addr, data);
    }

    return ret;
}

int32_t HD_FlashWriteMem(uint32_t addr,
                         const uint8_t *data,
                         uint32_t len)
{
    int32_t ret = 0;
    if (len >= BY25XX_BUFF_LEN || !data)
    {
        ret = -1;
    }

    if (!ret)
    {
        memcpy(auc_qspi1_data, data, len);
        MX_QSPI_1LSetup(BY25_CMD_PAGE_PROGRAM,
                        addr,
                        QSPI_ADDRESS_1_LINE,
                        len);
    }

    if (!ret)
    {
        MX_QSPI_Transmit_DMA(addr, auc_qspi1_data);
    }

    return ret;
}
