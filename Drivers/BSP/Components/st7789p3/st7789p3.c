#include "cmsis_os.h"
#include <stdint.h>
#include <main.h>
#include <helpers.h>
#include <task_spi.h>
#include "gpio.h"
#include "tim.h"
#include "st7789p3.h"
#include <lcd_driver.h>
#include <errno.h>
#include <stdint.h>

#define BIT(byte, pos, bit) ((((byte) & (1LU << bit)) ? 1 : 0) << pos)
extern SPI_HandleTypeDef hspi1;

/** @array Init command */

typedef struct disp_cmd
{
    uint8_t dc : 1;
    uint8_t byte;
} disp_cmd_t;

extern TIM_HandleTypeDef htim3;

static const disp_cmd_t INIT_ST7789[] = {
    {.byte = st77xx_swreset, .dc = st77xx_dc_cmd}, // Software reset, no arguments, delay >120ms
    {.byte = st77xx_slpout, .dc = st77xx_dc_cmd},  // Out of sleep mode, no arguments, delay >120ms
    {.byte = st77xx_colmod, .dc = st77xx_dc_cmd},
    {.byte = 0x06, .dc = st77xx_dc_data},         // Set color mode, RGB666
    {.byte = st77xx_invoff, .dc = st77xx_dc_cmd}, // Set invert color mode off
    {.byte = st77xx_madctl, .dc = st77xx_dc_cmd},
    {.byte = 0x00, .dc = st77xx_dc_data},
    {.byte = st77xx_raset, .dc = st77xx_dc_cmd},
    {.byte = (uint8_t)(ST7789_YS >> 8), .dc = st77xx_dc_data},
    {.byte = (uint8_t)ST7789_YS, .dc = st77xx_dc_data},
    {.byte = (uint8_t)(ST7789_YE >> 8), .dc = st77xx_dc_data},
    {.byte = (uint8_t)(ST7789_YE), .dc = st77xx_dc_data},
    {.byte = st77xx_caset, .dc = st77xx_dc_cmd},
    {.byte = (uint8_t)(ST7789_XS >> 8), .dc = st77xx_dc_data},
    {.byte = (uint8_t)ST7789_XS, .dc = st77xx_dc_data},
    {.byte = (uint8_t)(ST7789_XE >> 8), .dc = st77xx_dc_data},
    {.byte = (uint8_t)ST7789_XE, .dc = st77xx_dc_data},
    {.byte = st77xx_dispon, .dc = st77xx_dc_cmd}}; // Display turn on

static void st7789_txBlocking(const uint8_t *data, size_t size)
{
    spi1SendDmaRequest(data, size);
    ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY);
}

static void st7789_cmdSeq(const disp_cmd_t *const cmdString, size_t len)
{
    for (size_t ii = 0; ii < len; ii++)
    {
        spi_cd(cmdString[ii].dc);
        st7789_txBlocking(&cmdString[ii].byte, 1);
        osDelay(5);
    }
}

static int st7789_init(struct lcd_driver *lcd)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    writepin(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_RESET);
    writepin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_SET);
    osDelay(150);
    writepin(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_SET);
    osDelay(150);
    st7789_cmdSeq(INIT_ST7789, ARRAYDIM(INIT_ST7789));
    return 0;
}

static int st7789_on(struct lcd_driver *lcd)
{
    const disp_cmd_t st7789TurnOn = {.byte = st77xx_dispon, .dc = st77xx_dc_cmd};
    st7789_cmdSeq(&st7789TurnOn, 1);
    return 0;
}

static int st7789_off(struct lcd_driver *lcd)
{
    const disp_cmd_t st7789TurnOff = {.byte = st77xx_dispoff, .dc = st77xx_dc_cmd};
    st7789_cmdSeq(&st7789TurnOff, 1);
    return 0;
}

static int st7789_ramwr()
{
    const disp_cmd_t st7789RamWrite = {.byte = st77xx_ramwr, .dc = st77xx_dc_cmd};
    st7789_cmdSeq(&st7789RamWrite, 1);
    spi_data();
    return 0;
}

int st7789_ramwrc()
{
    const disp_cmd_t st7789RamWriteC = {.byte = st77xx_ramwrc, .dc = st77xx_dc_cmd};
    st7789_cmdSeq(&st7789RamWriteC, 1);
    spi_data();
    return 0;
}

static int st7789_rotate(struct lcd_driver *lcd, const uint8_t angle)
{
    if (st77xx_rotate_270 >= angle)
        return EINVAL;

    const disp_cmd_t st7789Rotate[] = {
        {.byte = st77xx_madctl, .dc = st77xx_dc_cmd},
        {.byte = angle, .dc = st77xx_dc_data}};

    st7789_cmdSeq(st7789Rotate, 2);
    return 0;
}

static int st7789_draw(struct lcd_driver *lcd, const uint8_t *buffer, size_t len)
{
    unsigned int lcdMaxBytes = lcd->bppx * (lcd->xend - lcd->xstart) * (lcd->xend - lcd->xstart);

    if (!buffer || (len > lcdMaxBytes))
        return EINVAL;

    st7789_ramwr();
    st7789_txBlocking(buffer, len);

    return 0;
}

static int st7789_fill(struct lcd_driver *lcd, const uint8_t *buffer, size_t pixelCnt)
{
    size_t pixelsPayload = 0;
    size_t pixelsFilled = 0;

    unsigned int start = HAL_TIM_BaseReadCounter(&htim2);
    unsigned int pixelTotal = (lcd->xend - lcd->xstart) * (lcd->yend - lcd->ystart);

    if (!buffer || (pixelCnt > pixelTotal))
        return EINVAL;

    st7789_ramwr();

    for (; pixelsFilled < pixelTotal;)
    {
        pixelsPayload = (pixelTotal - pixelsFilled) > pixelCnt ? pixelCnt : pixelTotal - pixelsFilled;
        st7789_txBlocking(buffer, lcd->bppx * pixelsPayload);
        pixelsFilled += pixelsPayload;
    }

    unsigned int end = HAL_TIM_BaseReadCounter(&htim2);
    return start <= end ? end - start : UINT32_MAX - start + end;
}

static int st7789_xydef(struct lcd_driver *lcd, const uint16_t xstart, const uint16_t xlen, const uint16_t ystart, const uint16_t ylen)
{
    if ((xstart + xlen > ST7789_XE) ||
        (ystart + ylen > ST7789_YE))
        return EINVAL;

    disp_cmd_t xWindowLims[] = {
        {.byte = st77xx_caset, .dc = st77xx_dc_cmd},
        {.byte = (uint8_t)((ystart + ST7789_YS) >> 8), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((ystart + ST7789_YS) - 1), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((ylen - ystart + ST7789_YS) >> 8), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((ylen - ystart + ST7789_YS) - 1), .dc = st77xx_dc_data},
    };
    st7789_cmdSeq(xWindowLims, ARRAYDIM(xWindowLims));

    disp_cmd_t yWindowLims[] = {
        {.byte = st77xx_raset, .dc = st77xx_dc_cmd},
        {.byte = (uint8_t)((xstart + ST7789_XS) >> 8), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((xstart + ST7789_XS) - 1), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((xlen - xstart + ST7789_XS) >> 8), .dc = st77xx_dc_data},
        {.byte = (uint8_t)((xlen - xstart + ST7789_XS) - 1), .dc = st77xx_dc_data},
    };
    st7789_cmdSeq(yWindowLims, ARRAYDIM(yWindowLims));

    return 0;
}

struct lcd_driver st7789p3 = {
    .init = st7789_init,
    .resize = st7789_xydef,
    .draw = st7789_draw,
    .rotate = st7789_rotate,
    .dispOff = st7789_off,
    .dispOn = st7789_on,
    .fill = st7789_fill,
    .xstart = 0,
    .xend = ST7789_WIDTH,
    .ystart = 0,
    .yend = ST7789_HEIGHT,
    .bppx = rgb_bppx};