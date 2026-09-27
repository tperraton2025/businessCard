#ifndef S_GUI_ITEM_H
#define S_GUI_ITEM_H

#include <sGui.h>
#include <sLcd.h>
#include <sRender.h>
#include <sRgb.h>

typedef struct sItem
{
    eGuiEnum type;
    psGui psGui;
    sArea sArea;
    sPos sPos;

    psLcd psLcd;
    psRender psRender;
} sItem;

eGuiEnum eGuiEnumGet(void *pvItem);

int iItemFillArea(sItem *, const sArea *, cpsRgb);
int iItemDrawString(sItem *, sArea *, struct sString *);

int iItemMove(sItem *, short, short);
int iItemResize(sItem *, sPos size);
int iItemSetWindow(sItem *, sArea* psArea);
int iItemGetWindow(sItem *pvItm, sArea* psArea);
int iAreasSanityCheck(const sArea *const psArea);

int iItemDrawWindow(sItem *, short, const sRgb *, const sRgb *);

#endif