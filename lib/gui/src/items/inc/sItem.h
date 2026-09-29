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

int32_t iItemFillArea(sItem *, const sArea *, cpsRgb);
int32_t iItemDrawString(sItem *, sArea *, struct sString *);

int32_t iItemMove(sItem *, short, short);
int32_t iItemResize(sItem *, sPos size);
int32_t iItemSetWindow(sItem *, sArea* psArea);
int32_t iItemGetWindow(sItem *pvItm, sArea* psArea);
int32_t iAreasSanityCheck(const sArea *const psArea);

int32_t iItemDrawWindow(sItem *, short, const sRgb *, const sRgb *);

#endif