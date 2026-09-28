#include "hd_BY25Qxx.h"

#include <core_util.h>
#include <main.h>
#include <string.h>

#define BY25XX_DELAY_MS (5000)
#define BY25XX_BUFF_LEN (256)

static unsigned char auc_qspi1_data[BY25XX_BUFF_LEN] = {0};

eHD_FlashStatus HD_FlashIdentify(void)
{
    memset(auc_qspi1_data, 0, 2);

    MX_QSPI_1LSetup(BY25_CMD_READ_ID_1L,
                    0,
                    1,
                    2,
                    BY25XX_DELAY_MS);
    MX_QSPI_Receive(0,
                    auc_qspi1_data,
                    BY25XX_DELAY_MS);

    unsigned char deviceId = auc_qspi1_data[0];
    unsigned char manufacturerId = auc_qspi1_data[1];

    return ((manufacturerId != BY25_ID_MANUFACTURER) ||
            (deviceId != BY25_ID_DEVICE));
}

eHD_FlashStatus HD_FlashCommand(HAL_BY25Qxx_cmds cmd)
{
    auc_qspi1_data[0] = cmd;

    MX_QSPI_Command(1, BY25XX_DELAY_MS);

    return MX_QSPI_Transmit(auc_qspi1_data,
                            BY25XX_DELAY_MS);
}

eHD_FlashStatus HD_FlashReset(void)
{
    HD_FlashCommand(BY25_CMD_EN_RST);
    HD_FlashCommand(BY25_CMD_RST_DEV);
    return EXT_FLASH_STATUS_OK;
}

eHD_FlashStatus HD_FlashWriteEnabled(void)
{
    unsigned short status = 0;
    HD_FlashGetStatus(&status);
    return (status & (1 << BY25_FLAG_WEL));
}

eHD_FlashStatus HD_FlashWriteInProgress(void)
{
    unsigned short status = 0;
    HD_FlashGetStatus(&status);
    return (status & (1 << BY25_FLAG_WIP));
}

eHD_FlashStatus HD_FlashGetStatus(unsigned short *status)
{
    memset(auc_qspi1_data, 0, sizeof(auc_qspi1_data));

    MX_QSPI_1LSetup(BY25_CMD_READ_STAT_1,
                    0,
                    0,
                    1,
                    BY25XX_DELAY_MS);
    MX_QSPI_Receive(0,
                    auc_qspi1_data,
                    BY25XX_DELAY_MS);

    MX_QSPI_1LSetup(BY25_CMD_READ_STAT_2,
                    0,
                    0,
                    1,
                    BY25XX_DELAY_MS);
    MX_QSPI_Receive(0,
                    auc_qspi1_data + 1,
                    BY25XX_DELAY_MS);

    *status = (auc_qspi1_data[1] << 8) | auc_qspi1_data[0];

    return 0;
}

eHD_FlashStatus HD_FlashSetStatus(unsigned short status)
{

    unsigned short dummy;

    HD_FlashGetStatus(&dummy);

    MX_QSPI_1LSetup(BY25_CMD_WRITE_EN,
                    0,
                    0,
                    1,
                    BY25XX_DELAY_MS);

    auc_qspi1_data[0] |= status & 0xff;
    auc_qspi1_data[1] |= (status >> 8) & 0xff;

    MX_QSPI_1LSetup(BY25_CMD_WRITE_STAT_1,
                    0,
                    0,
                    2,
                    BY25XX_DELAY_MS);

    MX_QSPI_Transmit(auc_qspi1_data,
                     BY25XX_DELAY_MS);

    return EXT_FLASH_STATUS_OK;
}

eHD_FlashStatus HD_FlashResetStatus(unsigned short status)
{

    MX_QSPI_1LSetup(BY25_CMD_WRITE_EN,
                    0,
                    0,
                    1,
                    BY25XX_DELAY_MS);

    HD_FlashGetStatus(&status);

    auc_qspi1_data[0] &= ~(status & 0xff);
    auc_qspi1_data[1] &= ~((status >> 8) & 0xff);

    MX_QSPI_1LSetup(BY25_CMD_WRITE_STAT_1,
                    0,
                    0,
                    2,
                    BY25XX_DELAY_MS);
    MX_QSPI_Transmit(auc_qspi1_data,
                     BY25XX_DELAY_MS);

    return EXT_FLASH_STATUS_OK;
}

eHD_FlashStatus HD_FlashEnable_QE(void)
{
    unsigned short status = (1 << BY25_FLAG_QE);

    HD_FlashSetStatus(status);

    return EXT_FLASH_STATUS_OK;
}

eHD_FlashStatus HD_FlashEnable_WP(void)
{
    return HD_FlashCommand(BY25_CMD_WRITE_DIS);
}

eHD_FlashStatus HD_FlashDisable_WP(void)
{
    return HD_FlashCommand(BY25_CMD_WRITE_EN);
}

eHD_FlashStatus HD_FlashRead(unsigned int addr,
                             unsigned char *data,
                             unsigned int len)
{
    MX_QSPI_1LSetup(BY25_CMD_READ_NORMAL,
                    addr,
                    1,
                    len,
                    BY25XX_DELAY_MS);

    MX_QSPI_Receive_DMA(addr, data);
    return EXT_FLASH_STATUS_OK;
}

eHD_FlashStatus HD_FlashWrite(unsigned int addr,
                              const unsigned char *data,
                              unsigned int len)
{
    if (len >= BY25XX_BUFF_LEN || !data)
    {
        return EXT_FLASH_STATUS_PARAM;
    }

    memcpy(auc_qspi1_data, data, len);

    MX_QSPI_1LSetup(BY25_CMD_PAGE_PROGRAM,
                    addr,
                    1,
                    len,
                    BY25XX_DELAY_MS);
    MX_QSPI_Transmit_DMA(addr, auc_qspi1_data);

    return EXT_FLASH_STATUS_OK;
}
