#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H
#include <stdint.h>
#include <stddef.h>

typedef struct lcd_driver
{
    int (*init)(struct lcd_driver *);
    int (*resize)(struct lcd_driver *, const uint16_t xstart, const uint16_t xlen, const uint16_t ystart, const uint16_t ylen);
    int (*fullSize)(struct lcd_driver *);
    int (*draw)(struct lcd_driver *, const uint8_t *buffer, size_t pixCnt);
    int (*fill)(struct lcd_driver *, const uint8_t *color, size_t pixCnt);
    int (*dimm)(struct lcd_driver *, uint8_t *percents);
    int (*rotate)(struct lcd_driver *, uint8_t angle);
    int (*dispOn)(struct lcd_driver *);
    int (*dispOff)(struct lcd_driver *);

    uint16_t xstart;
    uint16_t xend;
    uint16_t ystart;
    uint16_t yend;
    uint16_t bppx;

} lcd_driver_t;

typedef lcd_driver_t *lcd_driver_h;
#endif