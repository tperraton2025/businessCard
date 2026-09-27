#ifndef GUI_H
#define GUI_H

#include <config.h>
#include <st7789xx.h>

#include <ansi.h>
#include <fonts.h>
#include <stdint.h> 
#include <sLcd.h>
#include <sRender.h>
#include <sArea.h>

typedef struct sGui *psGui;
typedef struct sTerm *psTerminal;
typedef struct sItem *psItem;

typedef int (*drvInit)(void *, void *);

/**    GUI      */

int iGuiInit(void *,
             drvInit,
             psRgbFrm,
             cpsRgb,
             cpsRgb,
             const unsigned int);

int iGuiPrintf(const char *const);

/** Terminal    */

void *iGuiTermOpen(void);

int iItemsSplit(void);
int iGuiSwitchItem(void *pvItem);

int iGuiFill(cpsRgb cpsRgb);
int iGuiTick(void);

int iGuiClearScreen(void);
#endif