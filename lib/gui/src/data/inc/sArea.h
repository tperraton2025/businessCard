#ifndef GUI_AREA_H
#define GUI_AREA_H

#include <sPoint.h>
#include <enum.h>
 
typedef struct
{
    sPoint start;
    sPoint end;
} sArea;

sArea sAreaNew(short xS, short xE, short yS, short yE);

int iAreaSet(sArea *frm, sPoint pos, sPoint size);
int iAreaExpand(sArea *frm, short pix);

int iAreaSplit(sArea *const _old, sArea *_new, eGuiEnum side);
int iAreaResize(sArea *frm, sPoint size);
int iAreaMove(sArea *frm, short mX, short mY);
int iAreaShrink(sArea *frm, short pix);

int iAreaInsideArea(const sArea *const container, const sArea *const contained);
int iPointInsideArea(const sArea *const area, const sPoint *const point);

void vAreasSwapXY(sArea *const _a);
short sAreaWidth(const sArea *const area);
short sAreaHeight(const sArea *const area);

#endif