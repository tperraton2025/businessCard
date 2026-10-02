#include <task_helpers.h>
#include <main.h>
#include <stdio.h>
#include <string.h>

#include <quadspi.h>
#include <task_ExtFlash.h>

#include <HD_ExtFlash.h>

#define FLASH_TEST_ADDRESS (0x00)
#define FLASH_TEST_STRING "Flash Test success !"

#define FLASH_TEST_ATTEMTS (5)

char aucFlashData[256];

int iExtFlashTask_IdentifyChip()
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

int iExtFlashTask_EnableWrite()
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

int iExtFlashTask_DisableWrite()
{
    unsigned int disabled = !HD_Flash_Wenabled();

    while (!disabled)
    {
        HD_Flash_Wdisable();
        vLog("enabling flash wp...", eLOG_LEVEL_INFO, 0);
        disabled = !HD_Flash_Wenabled();
        osDelay(5);
    }
    if (disabled)
    {
        vLog("disabled flash write", eLOG_LEVEL_INFO, 0);
    }
    else
    {
        vLog("couldnot disable write", eLOG_LEVEL_ERROR, 0);
    }
    return disabled;
}

int iExtFlashTask_Wdata(uint32_t u32Addr,
                        uint8_t *u8Data,
                        uint16_t u16Len)
{
    iExtFlashTask_EnableWrite();

    ulTaskNotifyTake(pdTRUE, 0);

    HD_Flash_Wdata(u32Addr,
                   u8Data,
                   u16Len);

    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);

    while (HD_Flash_Wip())
    {
        vLog("wip...", eLOG_LEVEL_INFO, 0);
        osDelay(5);
    }

    iExtFlashTask_DisableWrite();
    return 0;
}

int iExtFlashTask_Rdata(uint32_t u32Addr,
                        uint8_t *u8Data,
                        uint16_t u16Len)
{
    ulTaskNotifyTake(pdTRUE, 0);

    HD_Flash_Rdata(u32Addr,
                   u8Data,
                   u16Len);

    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    return 0;
}

int iExtFlashTask_Test()
{
    iExtFlashTask_Wdata(FLASH_TEST_ADDRESS,
                        (uint8_t*)FLASH_TEST_STRING,
                        sizeof(FLASH_TEST_STRING));
    iExtFlashTask_Rdata(FLASH_TEST_ADDRESS,
                        (uint8_t *)aucFlashData,
                        sizeof(FLASH_TEST_STRING));

    if (!strncmp(FLASH_TEST_STRING,
                 (const char *)aucFlashData,
                 sizeof(FLASH_TEST_STRING)))
    {
        vLog((const char *)aucFlashData, eLOG_LEVEL_INFO, 0);
        memset(aucFlashData,
               0,
               sizeof(aucFlashData));
        return 0;
    }
    vLog("Flash test failed !", eLOG_LEVEL_ERROR, 0);
    return -1;
}
