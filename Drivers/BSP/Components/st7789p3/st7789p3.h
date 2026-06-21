#pragma once
#include <stdint.h>
#include <gpio.h>

#define max(_a, _b) (_a > _b ? _a : _b)
#define min(_a, _b) (_a < _b ? _a : _b)

#define rgb_bppx (3U)

#define spi_cd(_cmd) HAL_GPIO_WritePin(SPI1_DISP_DC_GPIO_Port, SPI1_DISP_DC_Pin, (GPIO_PinState)_cmd)
#define spi_data() HAL_GPIO_WritePin(SPI1_DISP_DC_GPIO_Port, SPI1_DISP_DC_Pin, GPIO_PIN_SET)
#define spi_cmd() HAL_GPIO_WritePin(SPI1_DISP_DC_GPIO_Port, SPI1_DISP_DC_Pin, GPIO_PIN_RESET)

#define spi_sel() writepin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_RESET);
#define spi_des() writepin(SPI1_DISP_CS_GPIO_Port, SPI1_DISP_CS_Pin, GPIO_PIN_SET);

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
    st77xx_nop = 0x00,     // This command is empty command.
    st77xx_swreset = 0x01, // The display module performs a software reset, registers are written with their SW reset default values
    st77xx_slpin = 0x10,   // In this mode the DC/DC converter is stopped, internal oscillator is stopped, and panel scanning is stopped.
    st77xx_slpout = 0x11,  // In this mode the DC/DC converter is enable, internal display oscillator is started, and panel scanning is started
    st77xx_ptlon = 0x12,   // This command turns on Partial mode. The partial mode window is described by the Partial Area command (30h)
    st77xx_noron = 0x13,   // This command turns the display to normal mode, Normal display mode on means partial mode off
    st77xx_invoff = 0x20,  // This command is used to recover from display inversion mode
    st77xx_invon = 0x21,   //
    st77xx_dispoff = 0x28, // In this mode, the output from Frame Memory is disabled and blank page inserted
    st77xx_dispon = 0x29,  // This command is used to recover from DISPLAY OFF mode.
    st77xx_caset = 0x2A,   // Column Address Set, XS, XE [15:0] < 239 (00Efh)): MV=”0”, XS, XE [15:0] < 319 (013Fh)): MV=”1”
    st77xx_raset = 0x2B,   // Row Address Set, 0 < YS [15:0] < YE [15:0] < 319 (013fh)): MV=”0”, 0 < YS [15:0] < YE [15:0] < 239 (00EFh)): MV=”1”
    st77xx_ramwr = 0x2C,   // Memory Write, This command is used to transfer data from MCU to frame memory.
    st77xx_ramwrc = 0x3C,  // Memory Write, This command is used to transfer data from MCU to frame memory.
    st77xx_ptlar = 0x30,   // Partial Area
    st77xx_madctl = 0x36,  // Memory Data Access Control
    st77xx_colmod = 0x3A,  // Interface Pixel Format
    st77xx_teoff = 0x34,   // Tearing Effect Line OFF
    st77xx_teon = 0x35,    // Tearing Effect Line On, This command is used to turn ON the Tearing Effect output signal from the TE signal line
    st77xx_vscsad = 0x37,  // Vertical Scroll Start Address of RAM
    st77xx_idmoff = 0x38,  // Idle Mode Off
    st77xx_idmon = 0x39,   // Idle Mode On
    st77xx_baseCmdEND = 0x39,

    st77xx_wrctrld = 0x53,     // Write CTRL Display
    st77xx_rgb = 0x00,         // RGB Mode
    st77xx_bgr = 0x08,         // BGR Mode
    st77xx_rotate_0 = 0x00,    // Normal    = left to right, refresh top-bottom
    st77xx_rotate_90 = 0x60,   // X-Y Exchange X-Mirror = rotation 90 degrees
    st77xx_rotate_180 = 0xC0,  // XY-Mirror = right to left, refresh bottom-top = rotation 180 degrees
    st77xx_rotate_270 = 0xA0,  // X-Y Exchange Y-Mirror
    st77xx_x_mirror = 0x40,    // X-Mirror  = right to left, refresh top-bottom
    st77xx_y_mirror = 0x80,    // Y-Mirror  = left to right, refresh bottom-top
    st77xx_xy_change = 0x20,   // X-Y Exchange
    st77xx_xy_change_xy = 0xD0 // X-Y Exchange X-Mirror Y-Mirror
} ST7789P3_cmd;
// Colors
// -----------------------------------
#define BLACK (0x0000)
#define WHITE (0xFFFFFF)
#define RED (0xF000)
#define BLUE (0x000F)

// AREA definition
// -----------------------------------
#define ST7789P3_300x76

#ifdef ST7789P3_300x76
#define ST7789_HEIGHT (284) // max columns / MV = 0 in MADCTL
#define ST7789_WIDTH (76)   // max rows / MV = 0 in MADCTL
#define ST7789_PIXELS_CNT ((uint32_t)(ST7789_HEIGHT * ST7789_WIDTH))

#define ST7789_XS (((82)))                            // min rows
#define ST7789_XE (((ST7789_XS + ST7789_WIDTH - 1)))  // max rows
#define ST7789_YS (((18)))                            // min columns
#define ST7789_YE (((ST7789_HEIGHT + ST7789_YS - 1))) // max columns
#endif

#ifdef ST7789VW_240x240
#define ST7789_HEIGHT ((uint16_t)(120)) // max columns / MV = 0 in MADCTL
#define ST7789_WIDTH ((uint16_t)(120))  // max rows / MV = 0 in MADCTL

#define ST7789_XS (((60)))                        // min rows
#define ST7789_XE (((ST7789_XS + ST7789_WIDTH)))  // max rows
#define ST7789_YS (((60)))                        // min columns
#define ST7789_YE (((ST7789_HEIGHT + ST7789_YS))) // max columns
#endif

#define ST7789_MARGIN_X (10)
#define ST7789_MARGIN_Y (45)
#define WINDOW_PIXELS (ST7789_WIDTH * ST7789_HEIGHT)
#define CHARS_COLS_LEN (5) // number of columns for chars
#define CHARS_ROWS_LEN (8) // number of rows for chars

#define SPI
