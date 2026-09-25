#ifndef GUI_H
#define GUI_H

#include <config.h>
#include <st7789xx.h>

#include <ansi.h>
#include <fonts.h>
#include <sArea.h>



typedef struct sGuiItem
{
    eGuiEnum type;
    sArea area;
    sPoint pos;
} sGuiItem;
 

typedef struct sGui *psGui;
typedef struct sTerm *psTerm;


typedef int (*drvInit)(void *, void *);

/**    GUI      */

int iGuiInit(void *,
             drvInit,
             psRgbFrm,
             cpsRgb,
             cpsRgb,
             const unsigned int);

int iGuiPrintf(const char *const);
int iGuiFillArea(const sArea *, cpsRgb);

int iGuiDrawChar(const sArea *frm,
                 const char chr,
                 const font_h font,
                 cpsRgb fColor,
                 cpsRgb bColor);
int iGuiDrawRectangle(const sArea *,
                      const sRgb *,
                      const sRgb *,
                      unsigned int);
int iGuiFill(cpsRgb);
 

/** Terminal    */

void *iGuiTermOpen(void);
int iGuiSwitchTerminal(psTerm);
int iGuiItemsSplit(void);

#endif