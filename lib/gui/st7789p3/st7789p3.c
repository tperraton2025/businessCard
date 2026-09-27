#include <gPort.h>
#include <sLcd.h>
#include <st7789p3.h>

#include <core_util.h>
#include <sLcd.h>
#include <sRgb.h>

/** @array Init command */

typedef struct sSt7789p3
{
    unsigned char madctl;
    short xoff;
    short yoff;

    short tfa;
    short vsa;
    short bfa;

    sArea fullArea;
    sArea activeArea;

} sSt7789p3;

struct sSt7789p3 st7789p3;
void *psSt7789p3 = &st7789p3;

static int iSt7789SetArea(void *pvDrv, const sArea *const area);

void iSt7789_cmd(const ST7789P3_cmd cmd)
{
    spi_cmd();
    unsigned char data = cmd;
    serial_transmit(&data, 1U);
}

void iSt7789_data(const unsigned char *data, const unsigned int size)
{
    spi_data();
    serial_transmit(data, size);
}

static int iSt7789On(void *pvDrv)
{
    iSt7789_cmd(st77xx_dispon);
    return 0;
}

static int iSt7789Off(void *pvDrv)
{
    iSt7789_cmd(st77xx_dispoff);
    return 0;
}

static int iSt7789Rotate(void *pvDrv, const eGuiEnum angle)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    if (eLCD_angle_LAST <= angle || eLCD_angle_FIRST > angle)
    {
        return -1;
    }

    if (eLCD_angle__90_DEG == angle)
    {
        iSt7789_cmd(st77xx_madctl);
        iSt7789_data(&driver->madctl, 1U);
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

static int iSt7789Upload(const unsigned char *const data,
                         unsigned int bufSize)
{
    if (!data | (bufSize > UINT16_MAX))
    {
        return -1;
    }

    iSt7789_cmd(st77xx_ramwr);
    iSt7789_data(data, bufSize);

    return 0;
}

static int iSt7789UploadCont(const unsigned char *const data,
                             unsigned int bufSize)
{
    if (!data | (bufSize > UINT16_MAX))
    {
        return -1;
    }

    iSt7789_cmd(st77xx_ramwrc);
    iSt7789_data(data, bufSize);

    return 0;
}

// TODO: add st7789 hal managements
static int iSt7789Dimm(void *pvDrv, const unsigned char width)
{
    stop_pwm();
    int ret = set_pwm(width * 10);
    start_pwm();
    return ret;
}

static int iSt7789SetArea(void *pvDrv, const sArea *const area)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    if ((area->end.sX < area->start.sX) ||
        (area->end.sX > ((driver->madctl & (1U << 5U)) ? CASET_MAX : RASET_MAX)) ||
        (area->end.sY < area->start.sY) ||
        (area->end.sY > ((driver->madctl & (1U << 5U)) ? RASET_MAX : CASET_MAX)))
    {
        return -1;
    }

    unsigned char windowLims[4] = {0};

    windowLims[0] = (unsigned char)((area->start.sX + driver->xoff) >> 8);
    windowLims[1] = (unsigned char)(area->start.sX + driver->xoff);
    windowLims[2] = (unsigned char)((area->end.sX + driver->xoff - 1) >> 8);
    windowLims[3] = (unsigned char)(area->end.sX + driver->xoff - 1);

    iSt7789_cmd(st77xx_caset);
    iSt7789_data(windowLims, ARRAY_DIM(windowLims));

    windowLims[0] = (unsigned char)((area->start.sY + driver->yoff) >> 8);
    windowLims[1] = (unsigned char)(area->start.sY + driver->yoff);
    windowLims[2] = (unsigned char)((area->end.sY + driver->yoff - 1) >> 8);
    windowLims[3] = (unsigned char)(area->end.sY + driver->yoff - 1);

    iSt7789_cmd(st77xx_raset);
    iSt7789_data(windowLims, ARRAY_DIM(windowLims));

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

static int iSt7789ResetArea(void *pvDrv)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;
    return iSt7789SetArea(driver, &driver->fullArea);
}

int iSt7789SetScroll(void *pvDrv, short scr)
{
    struct sSt7789p3 *driver = (struct sSt7789p3 *)pvDrv;

    unsigned char data[] = {driver->bfa >> 8, driver->bfa & 0xff,
                            driver->vsa >> 8, driver->vsa & 0xff,
                            driver->tfa >> 8, driver->tfa & 0xff};

    iSt7789_cmd(st77xx_vsmod);
    iSt7789_data(data, sizeof(data)); // Set color mode, RGB666

    data[0] = scr >> 8;
    data[1] = scr & 0xff;

    iSt7789_cmd(st77xx_vscsad);
    iSt7789_data(data, 2U); // Set color mode, RGB666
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

static int iSt7789SetPixFmt(const eGuiEnum fmt)
{
    const unsigned char data = iSt7789GetPixFmt(fmt);
    if (!data)
        return -1;
    iSt7789_cmd(st77xx_colmod);
    iSt7789_data(&data, 1U); // Set color mode, RGB666
    return 0;
}

int iSt7789p3Init(void *pvDrv, void *pvFuncs)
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

    start_pwm();
    spi_unsel();

    lcd_assert_rst_pin();
    sleep(150);
    lcd_deassert_rst_pin();
    sleep(150);

    iSt7789_cmd(st77xx_swreset); // Software reset, no arguments, delay >120ms
    iSt7789_cmd(st77xx_slpout);  // Out of sleep mode, no arguments, delay >120ms
    iSt7789_cmd(st77xx_invoff);  // Set invert color mode off

    int ret = 0;

    ret = funcs->rotate(pvDrv, eLCD_angle__90_DEG);

    if (!ret)
    {
        ret = funcs->scroll(pvDrv, 0);
    }

    iSt7789_cmd(st77xx_dispon); // Display turn on

    return ret;
}
