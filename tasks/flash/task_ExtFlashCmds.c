#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <core_util.h>

#include <task_ExtFlash.h>

#include "usb_device.h"
#include <HD_ExtFlash.h>

#include <ff.h>
#include <ff_help.h>

char aucFlashData[256];

int32_t iExtFlash_IdentifyChip()
{
    if (!HD_Flash_Identify())
    {
        vLog("id flash", eLOG_LEVEL_INFO, 0);
        return 0;
    }
    else
    {
        vLog("id flash", eLOG_LEVEL_ERROR, 0);
        return -1;
    }
}

int32_t iExtFlashTask_EnableWrite()
{
    int32_t enabled = HD_Flash_Wenabled();

    while (!enabled)
    {
        HD_Flash_Wenable();
        enabled = HD_Flash_Wenabled();
    }
    if (enabled)
    {
        vLog("enabled flash wp", eLOG_LEVEL_INFO, 0);
    }
    else
    {
        vLog("couldnot disable wp", eLOG_LEVEL_ERROR, 0);
    }
    return enabled;
}

int32_t iExtFlashTask_Wdata(uint32_t u32_addr,
                            uint8_t *u8_data,
                            uint16_t u16_len)
{
    iExtFlashTask_EnableWrite();

    ulTaskNotifyTake(pdTRUE, 0);

    HD_Flash_Wdata(u32_addr, u8_data, u16_len);

    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    while (HD_Flash_Wip())
    {
        vLog("wip...", eLOG_LEVEL_INFO, 0);
        osDelay(5);
    }
    return 0;
}

int32_t iExtFlash_Wdata(uint32_t u32_addr,
                        const uint8_t *u8_data,
                        uint16_t u16_len)
{
    for (size_t ii = 0; ii < u16_len; ii += 256)
    {
        while (HD_Flash_Wip())
        {
        }

        while (!HD_Flash_Wenabled())
        {
            HD_Flash_Wenable();
        }

        HD_Flash_Wdata(u32_addr + ii,
                       u8_data + ii,
                       MIN(256, u16_len - ii));

        while (!HD_Flash_Ready())
        {
        }
    }
    return 0;
}

int32_t iExtFlash_Rdata(uint32_t u32_addr,
                        uint8_t *u8_data,
                        uint16_t u16_len)
{
    memset(u8_data, 0, u16_len);

    HD_Flash_Rdata(u32_addr,
                   u8_data,
                   u16_len);

    return 0;
}

int32_t iExtFlashTask_Rdata(uint32_t u32_addr,
                            uint8_t *u8_data,
                            uint16_t u16_len)
{
    memset(u8_data, 0, u16_len);

    ulTaskNotifyTake(pdTRUE, 0);

    HD_Flash_Rdata(u32_addr,
                   u8_data,
                   u16_len);

    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return 0;
}

int32_t iExtFlashTask_Test(uint32_t u32_add)
{
    assert(u32_add % 256 == 0);

    char testString[256] = {0};

    memset(testString, 0xaa, sizeof(testString));

    iExtFlashTask_Wdata(u32_add,
                        (uint8_t *)testString,
                        sizeof(testString));
    iExtFlashTask_Rdata(u32_add,
                        (uint8_t *)aucFlashData,
                        sizeof(testString));

    if (!strncmp(testString,
                 (const char *)aucFlashData,
                 sizeof(testString)))
    {
        vLog((const char *)aucFlashData, eLOG_LEVEL_INFO, 0);
        return 0;
    }

    vLog("Flash test failed !", eLOG_LEVEL_ERROR, 0);
    return -1;
}

void vExtFlashTask_OpenUSB(void)
{
    vLog("Initializing USB mass storage", eLOG_LEVEL_INFO, 0);
    MX_USB_Device_Init();
}

uint32_t uiLogPostExtFlash(const struct sLogMsg *const log)
{
    FIL *log_file = malloc(sizeof(FIL));
    assert(log_file);

    uint8_t flag = FA_OPEN_APPEND | FA_READ | FA_WRITE;

    FRESULT ret = f_open(log_file, "0:/log.txt", flag | FA_CREATE_NEW);
    if (FR_OK == ret)
    {
        f_expand(log_file, 1024, FEXP_ALLOC);
    }
    else if (FR_EXIST == ret)
    {
        ret = f_open(log_file, "0:/log.txt", flag | FA_OPEN_EXISTING);
    }

    if (FR_OK == ret)
    {
        ret = f_printf(log_file,
                       "%-s",
                       pccLogStr((const void *const)log));
        assert(ret > 0);
        ret = f_sync(log_file);
        assert(FR_OK == ret);
        f_close(log_file);
    }
    free(log_file);
    return ret;
}