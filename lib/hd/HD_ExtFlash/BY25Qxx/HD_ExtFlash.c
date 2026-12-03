#include "BY25Q16AW.h"
#include <HD_ExtFlash.h>
#include <main.h>

#include <HD_GPIO.h>
#include <core_assert.h>
#include <stdint.h>
#include <string.h>

static uint8_t auc_qspi1_data[BY25XX_BUFF_LEN] = {0};

static uint8_t HD_Flash_Wstatus(uint32_t setflags, uint32_t rstflags);

uint32_t forbiddenAddress;

uint8_t *HD_Flash_Buffer(void)
{
    return auc_qspi1_data;
}

uint32_t HD_Flash_BufferLen()
{
    return BY25XX_BUFF_LEN;
}

uint32_t HD_Flash_SectorSize(void)
{
    return BY25XX_SECTOR_SIZE;
}

void HD_Flash_LogForbiddenAdress(uint32_t addr)
{
    forbiddenAddress = addr;
}

int32_t HD_Flash_Init(void)
{
    uint8_t data[2] = {0};

    MX_QUADSPI1_Init();

    MX_QSPI_1LSetup(BY25_CMD_READ_ID_1L,
                    BY25XX_DEF_ADDR,
                    QSPI_ADDRESS_1_LINE,
                    BY25XX_CHIPID_LEN);

    MX_QSPI_Receive(data);

    uint8_t deviceId = data[0];
    uint8_t manufacturerId = data[1];

    return ((manufacturerId != BY25_ID_DEVICE) ||
            (deviceId != BY25_ID_MANUFACTURER));
}

int32_t HD_Flash_IssueCommand(HAL_BY25Qxx_cmds cmd)
{
    uint8_t data[2] = {cmd};
    MX_QSPI_SetupRawBytes(BY25XX_COMMAND_LEN);
    return MX_QSPI_Transmit(data);
}

int32_t HD_Flash_Rstatus(uint32_t *status)
{

    uint8_t cmmds[3] = {BY25_CMD_READ_STAT_1,
                        BY25_CMD_READ_STAT_2,
                        BY25_CMD_READ_STAT_3};
    uint8_t data[3] = {0};

    for (size_t ii = 0; ii < BY25XX_STATUS_LEN; ii++)
    {
        MX_QSPI_1LSetup(cmmds[ii],
                        BY25XX_DEF_ADDR,
                        QSPI_ADDRESS_NONE,
                        1);
        MX_QSPI_Receive(&data[ii]);
    }

    *status = (data[2] << 16) | (data[1] << 8) | data[0];

    return 0;
}

static uint8_t HD_Flash_Wstatus(uint32_t setflags, uint32_t rstflags)
{
    uint32_t status = 0;

    HD_Flash_Rstatus(&status);

    status &= ~rstflags;
    status &= ~setflags;
    status |= setflags;

    HD_Flash_Wip();

    uint8_t cmmds[3] = {BY25_CMD_WRITE_STAT_1,
                        BY25_CMD_WRITE_STAT_2,
                        BY25_CMD_WRITE_STAT_3};
    uint8_t data[3] = {0xff & (status),
                       0xff & (status >> 8),
                       0xff & (status >> 16)};

    for (size_t ii = 0; ii < BY25XX_STATUS_LEN; ii++)
    {
        HD_Flash_WEn();
        MX_QSPI_1LSetup(cmmds[ii],
                        BY25XX_DEF_ADDR,
                        QSPI_ADDRESS_NONE,
                        1);
        MX_QSPI_Transmit(&data[ii]);
        HD_Flash_Wip();
    }

    HD_Flash_Rstatus(&status);

    return (((status ^ setflags) & setflags) |
            ((status & rstflags) & rstflags));
}

int32_t HD_Flash_QuEn(void)
{
    uint32_t quadenable = (1U << BY25_FLAG_QE);
    int32_t ret = HD_Flash_Wstatus(quadenable, 0);
    return ret;
}

int32_t HD_Flash_WpDis()
{
    HD_GPIO_Init("flash wp");
    HD_Gpio_Set(HD_Gpio_ByName("flash wp"), 1);

    uint32_t protect = (1 << BY25_FLAG_SRP0) |
                       (1 << BY25_FLAG_SRP1) |
                       (1 << BY25_FLAG_BP0) |
                       (1 << BY25_FLAG_BP1) |
                       (1 << BY25_FLAG_BP2) |
                       (1 << BY25_FLAG_BP3) |
                       (1 << BY25_FLAG_BP4);
    int32_t ret = HD_Flash_Wstatus(0, protect);

    HD_GPIO_Init("flash qspi io 2");
    return ret;
}

int32_t HD_Flash_WpEn()
{
    uint32_t protect = (1 << BY25_FLAG_BP0) |
                       (1 << BY25_FLAG_BP1) |
                       (1 << BY25_FLAG_BP2) |
                       (1 << BY25_FLAG_BP3) |
                       (1 << BY25_FLAG_BP4);
    return HD_Flash_Wstatus(protect, 0);
}

int32_t HD_Flash_WEn(void)
{
    uint32_t status = 0;
    HD_Flash_IssueCommand(BY25_CMD_WRITE_EN);
    do
    {
        HD_Flash_Rstatus(&status);
    } while (!(status & (1 << BY25_FLAG_WEL)));
    return 0;
}

int32_t HD_Flash_WDis(void)
{
    uint32_t status = 0;
    HD_Flash_IssueCommand(BY25_CMD_WRITE_DIS);
    do
    {
        HD_Flash_Rstatus(&status);
    } while (status & (1 << BY25_FLAG_WEL));
    return 0;
}

int32_t HD_Flash_Wip(void)
{
    uint32_t status = 0;
    HD_Flash_Rstatus(&status);
    while (status & (1 << BY25_FLAG_WIP))
    {
        HD_Flash_Rstatus(&status);
    }
    return 0;
}

int32_t HD_Flash_Reset(void)
{
    HD_Flash_Wip();
    HD_Flash_IssueCommand(BY25_CMD_EN_RST);
    HD_Flash_IssueCommand(BY25_CMD_RST_DEV);
    return 0;
}

int32_t HD_Flash_EraseSector(uint32_t addr)
{
    assert(addr < ((1 << 24) - 1));
    uint8_t data[4] = {BY25_CMD_ERASE_SECT,
                       (addr >> 16) & 0xff,
                       (addr >> 8) & 0xff,
                       (addr)&0xff};
    MX_QSPI_SetupRawBytes(4);
    return MX_QSPI_Transmit(data);
}

int32_t HD_Flash_Rdata(uint32_t addr,
                       uint8_t *data,
                       uint32_t len)
{
    assert(addr < ((1 << 24) - 1));

#ifdef ENABLE_QUAD_SPI
    assert(HAL_OK == MX_QSPI_4LSetup(BY25_CMD_READ_QUAD,
                                     addr,
                                     len,
                                     8U));
#else
    assert(HAL_OK == MX_QSPI_1LSetup(BY25_CMD_READ_NORMAL,
                                     addr,
                                     QSPI_ADDRESS_1_LINE,
                                     len));
#endif
    assert(HAL_OK == MX_QSPI_Receive(data));

    return HAL_OK;
}

int32_t HD_Flash_Wdata(uint32_t addr,
                       const uint8_t *data,
                       uint32_t len)
{
    int32_t ret = 0;

    assert(addr < ((1 << 24) - 1));

    if (!data)
    {
        return HAL_ERROR;
    }
#ifdef ENABLE_QUAD_SPI
    assert(HAL_OK == MX_QSPI_4LSetup(BY25_CMD_QUAD_PROGRAM,
                                     addr,
                                     len,
                                     0));
#else
    assert(HAL_OK == MX_QSPI_1LSetup(BY25_CMD_PAGE_PROGRAM,
                                     addr,
                                     QSPI_ADDRESS_1_LINE,
                                     len));
    assert(HAL_OK == MX_QSPI_Transmit(data));
#endif

    return ret;
}

int32_t HD_Flash_Rdata_DMA(uint32_t addr,
                           uint8_t *data,
                           uint32_t len)
{
    assert(addr < ((1 << 24) - 1));

    int32_t ret = MX_QSPI_1LSetup(BY25_CMD_READ_NORMAL,
                                  addr,
                                  QSPI_ADDRESS_1_LINE,
                                  len);
    if (ret == HAL_OK)
    {
        ret = MX_QSPI_Receive_DMA(data);
    }
    return ret;
}

int32_t HD_Flash_Wdata_DMA(uint32_t addr,
                           const uint8_t *data,
                           uint32_t len)
{
    int32_t ret = 0;

    assert(addr < ((1 << 24) - 1));

    if (!data)
    {
        ret = HAL_ERROR;
    }

    if (!ret)
    {
        ret = MX_QSPI_1LSetup(BY25_CMD_READ_NORMAL,
                              addr,
                              QSPI_ADDRESS_1_LINE,
                              len);
    }

    if (ret == HAL_OK)
    {
        ret = MX_QSPI_Transmit_DMA(data);
    }

    return ret;
}

int32_t HD_Flash_Ready()
{
    while (HAL_QSPI_STATE_READY != HAL_QSPI_GetState(&hqspi1))
    {
    }
    return HAL_QSPI_GetState(&hqspi1);
}

int32_t HD_Flash_CheckRead(uint32_t u32_addr, const uint8_t *buffer)
{
    memset(HD_Flash_Buffer(), 0, HD_Flash_BufferLen());
    assert(HAL_OK == HD_Flash_Rdata(u32_addr,
                                    HD_Flash_Buffer(),
                                    HD_Flash_BufferLen()));

    if (memcmp(buffer, auc_qspi1_data, HD_Flash_BufferLen()))
    {
        HD_Flash_LogForbiddenAdress(u32_addr);
        return -1;
    }

    return 0;
}

int32_t HD_Flash_WaitEraseCplt(uint32_t u32_addr)
{
    uint32_t ssize = HD_Flash_SectorSize();
    uint32_t bsize = HD_Flash_BufferLen();

    for (uint32_t attempts = 1000;
         attempts;
         attempts--)
    {
        assert(!HD_Flash_Rdata(u32_addr + ssize - bsize,
                               HD_Flash_Buffer(),
                               bsize));

        for (size_t ii = 0; ii < bsize; ii++)
        {
            if (HD_Flash_Buffer()[ii] != 0xff)
            {
                if (attempts)
                {
                    break;
                }
                // TODO: should I remove this ?
                // as sector erase was proven to work.
                HD_Flash_LogForbiddenAdress(u32_addr + ii);
            }
        }
    }
}
