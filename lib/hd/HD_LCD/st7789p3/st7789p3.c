#include <gPort.h>
#include <sLcd.h>
#include <st7789p3.h>

#include <HD_GPIO.h>
#include <HD_SPI.h>

#include <core_assert.h>
#include <core_util.h>
#include <sLcd.h>
#include <sRgb.h>

/** @array Init command */

static TaskHandle_t pTask = NULL;

typedef struct sSt7789p3
{
    uint8_t madctl;
    short xoff;
    short yoff;

    short tfa;
    short vsa;
    short bfa;

    sArea fullArea;
    sArea activeArea;

    pcsGpioDef psGpio_dc;
    pcsGpioDef psGpio_en;

    psSpiDev psLcdSpi;

} sSt7789p3;

struct sSt7789p3 st7789p3;
void *psSt7789p3 = &st7789p3;

static int32_t iSt7789SetArea(void *pvDrv, const sArea *const area);

void iSt7789_cmd(void *pvDrv, const ST7789P3_cmd cmd)
{
    uint8_t data = cmd;
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    pTask = xTaskGetCurrentTaskHandle();
    assert(!HD_Gpio_Set(driver->psGpio_dc, 0));

    HD_SPI_Select(driver->psLcdSpi);
    assert(!HD_SPI_Transmit_DMA(driver->psLcdSpi, &data, 1U, HD_SPI_TxCpltCallback));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    HD_SPI_UnSelect(driver->psLcdSpi);
}

void iSt7789_data(void *pvDrv, const uint8_t *data, const uint32_t size)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    pTask = xTaskGetCurrentTaskHandle();
    assert(!HD_Gpio_Set(driver->psGpio_dc, 1));
    HD_SPI_Select(driver->psLcdSpi);
    assert(!HD_SPI_Transmit_DMA(driver->psLcdSpi, data, size, HD_SPI_TxCpltCallback));
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
    HD_SPI_UnSelect(driver->psLcdSpi);
}

static int32_t iSt7789On(void *pvDrv)
{
    iSt7789_cmd(pvDrv, st77xx_dispon);
    return 0;
}

static int32_t iSt7789Off(void *pvDrv)
{
    iSt7789_cmd(pvDrv, st77xx_dispoff);
    return 0;
}

static int32_t iSt7789Rotate(void *pvDrv, const eGuiEnum angle)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    if (eLCD_angle_LAST <= angle || eLCD_angle_FIRST > angle)
    {
        return -1;
    }

    if (eLCD_angle__90_DEG == angle)
    {
        iSt7789_cmd(pvDrv, st77xx_madctl);
        iSt7789_data(pvDrv, &driver->madctl, 1U);
    }

    if (eLCD_angle__90_DEG == angle)
    {
        short copy = driver->xoff;
        driver->xoff = driver->yoff;
        driver->yoff = copy;
        vAreasSwapXY(&driver->fullArea);
    }

    iSt7789SetArea(driver, &driver->fullArea);

    return 0;
}

static int32_t iSt7789Upload(void *pvDrv,
                             const uint8_t *const data,
                             uint32_t bufSize)
{
    if (!data | (bufSize > UINT16_MAX))
    {
        return -1;
    }

    iSt7789_cmd(pvDrv, st77xx_ramwr);
    iSt7789_data(pvDrv, data, bufSize);

    return 0;
}

static int32_t iSt7789UploadCont(void *pvDrv, const uint8_t *const data,
                                 uint32_t bufSize)
{
    if (!data | (bufSize > UINT16_MAX))
    {
        return -1;
    }

    iSt7789_cmd(pvDrv, st77xx_ramwrc);
    iSt7789_data(pvDrv, data, bufSize);

    return 0;
}

// TODO: add st7789 hal managements
static int32_t iSt7789Dimm(void *pvDrv, const uint8_t width)
{
    pwm_stop();
    int32_t ret = pwm_set_dc(width * 10);
    pwm_start();
    return ret;
}

static int32_t iSt7789SetArea(void *pvDrv, const sArea *const area)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    if ((area->end.sX < area->start.sX) ||
        (area->end.sX > ((driver->madctl & (1U << 5U)) ? CASET_MAX : RASET_MAX)) ||
        (area->end.sY < area->start.sY) ||
        (area->end.sY > ((driver->madctl & (1U << 5U)) ? RASET_MAX : CASET_MAX)))
    {
        return -1;
    }

    uint8_t windowLims[4] = {0};

    windowLims[0] = (uint8_t)((area->start.sX + driver->xoff) >> 8);
    windowLims[1] = (uint8_t)(area->start.sX + driver->xoff);
    windowLims[2] = (uint8_t)((area->end.sX + driver->xoff - 1) >> 8);
    windowLims[3] = (uint8_t)(area->end.sX + driver->xoff - 1);

    iSt7789_cmd(pvDrv, st77xx_caset);
    iSt7789_data(pvDrv, windowLims, ARRAY_DIM(windowLims));

    windowLims[0] = (uint8_t)((area->start.sY + driver->yoff) >> 8);
    windowLims[1] = (uint8_t)(area->start.sY + driver->yoff);
    windowLims[2] = (uint8_t)((area->end.sY + driver->yoff - 1) >> 8);
    windowLims[3] = (uint8_t)(area->end.sY + driver->yoff - 1);

    iSt7789_cmd(pvDrv, st77xx_raset);
    iSt7789_data(pvDrv, windowLims, ARRAY_DIM(windowLims));

    driver->activeArea.start.sX = area->start.sX;
    driver->activeArea.end.sX = area->end.sX;
    driver->activeArea.start.sY = area->start.sY;
    driver->activeArea.end.sY = area->end.sY;

    return 0;
}

static sArea sAreaSt7789GeArea(void *pvDrv)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;
    sArea ret = driver->activeArea;
    return ret;
}

static sArea sAreaSt7789GetFull(void *pvDrv)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;
    sArea ret = driver->fullArea;
    return ret;
}

static int32_t iSt7789ResetArea(void *pvDrv)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;
    return iSt7789SetArea(driver, &driver->fullArea);
}

int32_t iSt7789SetScroll(void *pvDrv, short scr)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    uint8_t data[] = {driver->bfa >> 8, driver->bfa & 0xff,
                      driver->vsa >> 8, driver->vsa & 0xff,
                      driver->tfa >> 8, driver->tfa & 0xff};

    iSt7789_cmd(pvDrv, st77xx_vsmod);
    iSt7789_data(pvDrv, data, sizeof(data)); // Set color mode, RGB666

    data[0] = scr >> 8;
    data[1] = scr & 0xff;

    iSt7789_cmd(pvDrv, st77xx_vscsad);
    iSt7789_data(pvDrv, data, 2U); // Set color mode, RGB666
    return 0;
}

ST7789P3_colorMode_t iSt7789GetPixFmt(const eGuiEnum fmt)
{
    switch (fmt)
    {
    case eRGB_12_BITS_444:
        return ST7789P3_PIX_FMT_12B;
    case eRGB_16_BITS_565:
        return ST7789P3_PIX_FMT_16B;
    case eRGB_18_BITS_666:
        return ST7789P3_PIX_FMT_18B;
    default:
        return 0;
    }
}

static int32_t iSt7789SetPixFmt(void *pvDrv, const eGuiEnum fmt)
{
    const uint8_t data = iSt7789GetPixFmt(fmt);
    if (!data)
        return -1;
    iSt7789_cmd(pvDrv, st77xx_colmod);
    iSt7789_data(pvDrv, &data, 1U); // Set color mode, RGB666
    return 0;
}

int32_t iSt7789p3Init(void *pvDrv, void *pvFuncs)
{
    struct sLcdm *funcs = (struct sLcdm *)pvFuncs;
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    funcs->enable = iSt7789On;
    funcs->disable = iSt7789Off;
    funcs->dimm = iSt7789Dimm;

    funcs->rotate = iSt7789Rotate;
    funcs->setArea = iSt7789SetArea;
    funcs->getArea = sAreaSt7789GeArea;
    funcs->getAreaFull = sAreaSt7789GetFull;
    funcs->resetArea = iSt7789ResetArea;
    funcs->scroll = iSt7789SetScroll;

    funcs->upload = iSt7789Upload;
    funcs->uploadCont = iSt7789UploadCont;
    funcs->setFmt = iSt7789SetPixFmt;

    driver->fullArea.start.sX = 0;
    driver->fullArea.end.sX = ST7789_WIDTH;
    driver->fullArea.start.sY = 0;
    driver->fullArea.end.sY = ST7789_HEIGHT;

    driver->xoff = ST7789_XS;
    driver->yoff = ST7789_YS;

    driver->activeArea.start = driver->fullArea.start;
    driver->activeArea.end = driver->fullArea.end;

    driver->madctl = MADCTL_MX | MADCTL_MV;

    driver->bfa = 0;
    driver->tfa = 0;
    driver->vsa = 320;

    driver->psGpio_dc = HD_Gpio_ByName("LCD dc pin");
    driver->psGpio_en = HD_Gpio_ByName("LCD nrst pin");

    HD_SPI_Init("SPI1");
    driver->psLcdSpi = HD_SPI_Device("SPI1", "LCD cs pin");

    pwm_start();

    HD_Gpio_Set(driver->psGpio_en, 0);
    sleep(150);

    HD_Gpio_Set(driver->psGpio_en, 1);
    sleep(150);

    iSt7789_cmd(pvDrv, st77xx_slpout); // Out of sleep mode, no arguments, delay >120ms
    iSt7789_cmd(pvDrv, st77xx_invoff); // Set invert color mode off

    int32_t ret = 0;

    ret = funcs->rotate(pvDrv, eLCD_angle__90_DEG);

    if (!ret)
    {
        ret = funcs->scroll(pvDrv, 0);
    }

    iSt7789_cmd(pvDrv, st77xx_dispon); // Display turn on

    return ret;
}

int32_t HD_SPI_TxCpltCallback(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    assert(pTask);
    vTaskNotifyGiveFromISR(pTask,
                           &xHigherPriorityTaskWoken);
    pTask = NULL;
    return 0;
}