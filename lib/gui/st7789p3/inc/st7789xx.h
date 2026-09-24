#ifndef ST7789xx_H
#define ST7789xx_H
#include <config.h>

/**     Display initializers */

#if ((1) == ST7789_P3)
extern void *psSt7789p3;
int iSt7789p3Init(void *, void *);
#endif

#endif