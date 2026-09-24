#ifndef ST7789P3_H
#define ST7789P3_H

#include <sRgb.h>
#include <sLcd.h> 

#define max(_a, _b) (_a > _b ? _a : _b)
#define min(_a, _b) (_a < _b ? _a : _b)

// AREA definition
// -----------------------------------
#define ST7789P3_300x76

#ifdef ST7789P3_300x76
#define ST7789_HEIGHT (284U) // max columns / MV = 0 in MADCTL
#define ST7789_WIDTH (76U)   // max rows / MV = 0 in MADCTL
#define ST7789_PIXELS_CNT ((uint32_t)(ST7789_HEIGHT * ST7789_WIDTH))

#define ST7789_XS (((82U))) // min rows
#define ST7789_YS (((18U))) // min columns

#define RASET_MAX (239)
#define CASET_MAX (319)
#endif

#ifdef ST7789VW_240x240
#define ST7789_HEIGHT ((unsigned short)(120U)) // max columns / MV = 0 in MADCTL
#define ST7789_WIDTH ((unsigned short)(120U))  // max rows / MV = 0 in MADCTL

#define ST7789_XS (((60U)))                       // min rows
#define ST7789_XE (((ST7789_XS + ST7789_WIDTH)))  // max rows
#define ST7789_YS (((60U)))                       // min columns
#define ST7789_YE (((ST7789_HEIGHT + ST7789_YS))) // max columns
#endif

#define ST7789_MARGIN_X (10U)
#define ST7789_MARGIN_Y (45U)
#define WINDOW_PIXELS (ST7789_WIDTH * ST7789_HEIGHT)
#define CHARS_COLS_LEN (5U) // number of columns for chars
#define CHARS_ROWS_LEN (8U) // number of rows for chars

#define MADCTL_MY (1U << 7U)
#define MADCTL_MX (1U << 6U)
#define MADCTL_MV (1U << 5U)

#ifdef __cplusplus
extern "C"
{
#endif

    // Command definition
    // -----------------------------------

    // Command definition
    // -----------------------------------
    typedef enum
    {
        st77xx_dc_cmd = 0,
        st77xx_dc_data = 1
    } st7789_dc;

    typedef enum
    {
        st77xx_baseCmdSTART = 0x00,
        st77xx_nop = 0x00, // This command is empty command.

        st77xx_swreset = 0x01, // The display module performs a software reset, registers are written with their SW reset default values
        st77xx_slpin = 0x10,   // In this mode the DC/DC converter is stopped, internal oscillator is stopped, and panel scanning is stopped.
        st77xx_slpout = 0x11,  // In this mode the DC/DC converter is enable, internal display oscillator is started, and panel scanning is started
        st77xx_ptlon = 0x12,   // This command turns on Partial mode. The partial mode window is described by the Partial Area command (30h)
        st77xx_noron = 0x13,   // This command turns the display to normal mode, Normal display mode on means partial mode off
        st77xx_invoff = 0x20,  // This command is used to recover from display inversion mode

        st77xx_invon = 0x21,   //
        st77xx_dispoff = 0x28, // In this mode, the output from Frame Memory is disabled and blank page inserted
        st77xx_dispon = 0x29,  // This command is used to recover from DISPLAY OFF mode.

        st77xx_caset = 0x2A,  // Column Address Set, XS, XE [15:0] < 239 (00Efh)): MV=”0”, XS, XE [15:0] < 319 (013Fh)): MV=”1”
        st77xx_raset = 0x2B,  // Row Address Set, 0 < YS [15:0] < YE [15:0] < 319 (013fh)): MV=”0”, 0 < YS [15:0] < YE [15:0] < 239 (00EFh)): MV=”1”
        st77xx_ramwr = 0x2C,  // Memory Write, This command is used to transfer data from MCU to frame memory.
        st77xx_ramwrc = 0x3C, // Memory Write, This command is used to transfer data from MCU to frame memory.
        st77xx_ptlar = 0x30,  // Partial Area
        st77xx_madctl = 0x36, // Memory Data Access Control

        st77xx_colmod = 0x3A, // Interface Pixel Format
        st77xx_teoff = 0x34,  // Tearing Effect Line OFF
        st77xx_teon = 0x35,   // Tearing Effect Line On, This command is used to turn ON the Tearing Effect output signal from the TE signal line

        st77xx_vsmod = 0x33,  // Vertical Scroll mode definition
        st77xx_vscsad = 0x37, // Vertical Scroll Start Address of RAM

        st77xx_idmoff = 0x38, // Idle Mode Off
        st77xx_idmon = 0x39,  // Idle Mode On
        st77xx_baseCmdEND = 0x39,

        st77xx_wrctrld = 0x53, // Write CTRL Display
    } ST7789P3_cmd;

    typedef enum
    {
        ST7789P3_colorFmtSTART = 0x00,
        ST7789P3_PIX_FMT_12B = 0b011,
        ST7789P3_PIX_FMT_16B = 0b101,
        ST7789P3_PIX_FMT_18B = 0b110,
        ST7789P3_colorFmtEND,
    } ST7789P3_colorMode_t;

#ifdef __cplusplus
}
#endif

#endif