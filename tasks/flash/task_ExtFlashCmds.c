#include <main.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <task_helpers.h>

#include <core_util.h>
#include <runtime.h>

#include <task_ExtFlash.h>

#include "usb_device.h"
#include <HD_ExtFlash.h>
#include <core_assert.h>

#include <ff.h>
#include <ff_help.h>

sAttrFlash *attrFlash(void);

int32_t iTaskFlash_EnableWrite()
{
    return HD_Flash_WEn();
}

int32_t iTaskFlash_Init()
{
    if (!HD_Flash_Init())
    {
        vLog("id flash success", eLOG_LEVEL_INFO, 0);

        HD_Flash_Reset();
        osDelay(100);
    }
    else
    {
        vLog("id flash failed", eLOG_LEVEL_ERROR, 0);
    }

    assert(!HD_Flash_WpDis());

#ifdef ENABLE_QUAD_SPI
    assert(!HD_Flash_QuEn());
#endif
    return 0;
}

int32_t iTaskFlash_Wait(void)
{
    while (!HD_Flash_Ready())
    {
    }
    HD_Flash_Wip();
}

int32_t iTaskFlash_ForbiddenSectors(uint32_t u32_addr)
{
    int32_t ret = (0x1e0000 < u32_addr) && (0x1fffff > u32_addr);
    return ret;
}

int32_t iTaskFlash_EraseSect(uint32_t u32_addr)
{
    int32_t ret = 0;
    runtime_init();
    runtime_start();

    iTaskFlash_EnableWrite();
    iTaskFlash_Wait();
    HD_Flash_EraseSector(u32_addr);
    iTaskFlash_Wait();
    HD_Flash_WaitEraseCplt(u32_addr);

    runtime_stop();
    runtime_eval();
    return ret;
}

int32_t iTaskFlash_Wdata(uint32_t u32_addr,
                        const uint8_t *u8_data,
                        uint16_t u16_len)
{
    int32_t ret = 0;

    /*iTaskFlash_EraseSect(u32_addr);*/

    uint32_t buffLen = HD_Flash_BufferLen();

    for (size_t ii = 0;
         ii < u16_len && !ret;
         ii += buffLen)
    {
        uint32_t txLen = MIN(buffLen, u16_len - ii);

        // tryagain:

        iTaskFlash_EnableWrite();

        ret = HD_Flash_Wdata(u32_addr + ii,
                             u8_data + ii,
                             txLen);
        iTaskFlash_Wait();

        if (HD_Flash_CheckRead(u32_addr + ii, u8_data + ii))
        {
            ret = -1;
            break;
        }
    }

    return ret;
}

int32_t iTaskFlash_Rdata(uint32_t u32_addr,
                        uint8_t *u8_data,
                        uint16_t u16_len)
{
    memset(u8_data, 0, u16_len);

    return HD_Flash_Rdata(u32_addr,
                          u8_data,
                          u16_len);
}

int32_t iTaskFlash_Wdata_DMA(uint32_t u32_addr,
                            const uint8_t *u8_data,
                            uint16_t u16_len)
{
    uint32_t buffLen = HD_Flash_BufferLen();
    int32_t ret = 0;
    for (size_t ii = 0;
         ii < u16_len && !ret;
         ii += buffLen)
    {
        iTaskFlash_EnableWrite();

        ret = HD_Flash_Wdata_DMA(u32_addr + ii,
                                 u8_data + ii,
                                 MIN(buffLen, u16_len - ii));

        xTaskNotifyWait(TASK_NOTIFY_QSPIW,
                        TASK_NOTIFY_QSPIW,
                        NULL,
                        HAL_MAX_DELAY);

        iTaskFlash_Wait();
    }
    return ret;
}

int32_t iTaskFlash_Rdata_DMA(uint32_t u32_addr,
                            uint8_t *u8_data,
                            uint16_t u16_len)
{
    memset(u8_data, 0, u16_len);

    int32_t ret = HD_Flash_Rdata_DMA(u32_addr,
                                     u8_data,
                                     u16_len);

    xTaskNotifyWait(TASK_NOTIFY_QSPIR,
                    TASK_NOTIFY_QSPIW,
                    NULL,
                    HAL_MAX_DELAY);
    return ret;
}

void vExtFlashTask_OpenUSB(void)
{
    sAttrFlash *attr = attrFlash();
    if (attr)
    {
        vLog("Initializing USB mass storage", eLOG_LEVEL_INFO, 0);
        MX_USB_Device_Init();
    }
}

void vExtFlashTask_CloseUSB(void)
{
    sAttrFlash *attr = attrFlash();
    if (attr)
    {
        MX_USB_Device_DeInit();
        vLog("Ejected USB mass storage", eLOG_LEVEL_INFO, 0);
    }
}
