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

int32_t iAreaSet(sArea *frm, sPos pos, sPos size);
int32_t iAreaExpand(sArea *frm, short pix);

int32_t iAreaSplit(sArea *const _old, sArea *_new, eGuiEnum side);
int32_t iAreaResize(sArea *frm, sPos size);
int32_t iAreaMove(sArea *frm, short mX, short mY);
int32_t iAreaShrink(sArea *frm, short pix);

int32_t iAreaInsideArea(const sArea *const container, const sArea *const contained);
int32_t iPointInsideArea(const sArea *const area, const sPos *const point);

void vAreasSwapXY(sArea *const _a);
short sAreaWidth(const sArea *const area);
short sAreaHeight(const sArea *const area);

#endif