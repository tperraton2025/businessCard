#ifndef GUI_AREA_H
#define GUI_AREA_H

#include <sPoint.h>
#include <enum.h>
#include <stdint.h> 
 
typedef struct
{
    sPos start;
    sPos end;
} sArea;

int iAreaSet(sArea *frm, sPos pos, sPos size);
int iAreaExpand(sArea *frm, short pix);

int iAreaSplit(sArea *const _old, sArea *_new, eGuiEnum side);
int iAreaResize(sArea *frm, sPos size);
int iAreaMove(sArea *frm, short mX, short mY);
int iAreaShrink(sArea *frm, short pix);

int iAreaInsideArea(const sArea *const container, const sArea *const contained);
int iPointInsideArea(const sArea *const area, const sPos *const point);

void vAreasSwapXY(sArea *const _a);
short sAreaWidth(const sArea *const area);
short sAreaHeight(const sArea *const area);

#endif