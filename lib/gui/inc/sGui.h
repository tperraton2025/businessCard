#ifndef GUI_H
#define GUI_H

#include <config.h>
#include <st7789xx.h>

#include <ansi.h>
#include <fonts.h>
#include <sArea.h>
#include <sLcd.h>
#include <sRender.h>
#include <stdint.h>

typedef struct sGui *psGui;
typedef struct sTerm *psTerminal;
typedef struct sItem *psItem;

typedef int32_t (*drvInit)(void *, void *);

/**    GUI      */

int32_t iGuiInit(void *,
                 drvInit,
                 psRgbFrm,
                 cpsRgb,
                 cpsRgb,
                 const uint32_t);

int32_t iGuiPrintf(const char *const);

/** Terminal    */

void *iGuiTermOpen(void);

int32_t iItemsSplit(void);
int32_t iGuiSwitchItem(void *pvItem);

int32_t iGuiFill(cpsRgb cpsRgb);
int32_t iGuiTick(void);

int32_t iGuiClearScreen(void);
#endif