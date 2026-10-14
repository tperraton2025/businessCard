#include <main.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <task_helpers.h>

#include <core_assert.h>
#include <core_util.h>

#include <task_ExtFlash.h>

#include "usb_device.h"
#include <HD_ExtFlash.h>

#define FLASH_TEST_STRING "Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test success !Flash Test suc\0"
#define FLASH_TEST_ATTEMTS (5)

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
    unsigned int enabled = HD_Flash_Wenabled();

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
    iExtFlashTask_Wdata(u32_add,
                        (uint8_t *)FLASH_TEST_STRING,
                        sizeof(FLASH_TEST_STRING));
    iExtFlashTask_Rdata(u32_add,
                        (uint8_t *)aucFlashData,
                        sizeof(FLASH_TEST_STRING));

    if (!strncmp(FLASH_TEST_STRING,
                 (const char *)aucFlashData,
                 sizeof(FLASH_TEST_STRING)))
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
