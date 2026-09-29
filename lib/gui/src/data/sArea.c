#include <gPort.h>
#include <core_assert.h>
#include <sArea.h>
#include <sPoint.h>

int32_t iAreaExpand(sArea *frm,
                short pix)
{
    if (iPointCheckSumX(&frm->start, -pix) ||
        iPointCheckSumX(&frm->end, pix) ||
        iPointCheckSumY(&frm->start, -pix) ||
        iPointCheckSumY(&frm->end, pix))
    {
        return -1;
    }
    iPointAdjustX(&frm->start, -pix);
    iPointAdjustX(&frm->end, pix);
    iPointAdjustY(&frm->start, -pix);
    iPointAdjustY(&frm->end, pix);
    return 0;
}

int32_t iAreaMove(sArea *frm,
              short mX, short mY)
{
    if (iPointCheckSumX(&frm->start, mX) ||
        iPointCheckSumX(&frm->end, mX) ||
        iPointCheckSumY(&frm->start, mY) ||
        iPointCheckSumY(&frm->end, mY))
    {
        return -1;
    }
    iPointAdjustX(&frm->start, mX);
    iPointAdjustX(&frm->end, mX);
    iPointAdjustY(&frm->start, mY);
    iPointAdjustY(&frm->end, mY);
    return 0;
}

int32_t iAreaResize(sArea *frm,
                sPos size)
{
    return iAreaSet(frm, sPointNew(frm->start.sX, frm->start.sY), size);
}

int32_t iAreaSet(sArea *frm, sPos point, sPos size)
{
    if (iPointCheckSumX(&point, size.sX) ||
        iPointCheckSumX(&point, 0) ||
        iPointCheckSumY(&point, size.sY) ||
        iPointCheckSumY(&point, 0))
    {
        return -1;
    }
    iPointSetX(&frm->start, point.sX);
    iPointSetX(&frm->end, point.sX + size.sX);
    iPointSetY(&frm->start, point.sY);
    iPointSetY(&frm->end, point.sY + size.sY);
    return 0;
}

int32_t iAreaShrink(sArea *frm, short pix)
{
    if (iPointCheckSumX(&frm->start, pix) ||
        iPointCheckSumX(&frm->end, -pix) ||
        iPointCheckSumY(&frm->start, pix) ||
        iPointCheckSumY(&frm->end, -pix))
    {
        return -1;
    }
    iPointAdjustX(&frm->start, pix);
    iPointAdjustX(&frm->end, -pix);
    iPointAdjustY(&frm->start, pix);
    iPointAdjustY(&frm->end, -pix);
    return 0;
}

int32_t isPointInsideArea(const sArea *const area, const sPos *const point)
{
    return (point->sX >= area->start.sX) &&
           (point->sX <= area->end.sX) &&
           (point->sY >= area->start.sY) &&
           (point->sY <= area->end.sY);
}

int32_t iAreaInsideArea(const sArea *const container, const sArea *const contained)
{
    return isPointInsideArea(container, &contained->end) &&
           isPointInsideArea(container, &contained->start);
}

int32_t iAreasEqual(const sArea *const _a, const sArea *const _b)
{
    return (_a->start.sX == _b->start.sX) &&
           (_a->end.sX == _b->end.sX) &&
           (_a->start.sY == _b->start.sY) &&
           (_a->end.sY == _b->end.sY);
}

int32_t iAreasSanityCheck(const sArea *const psArea)
{
    return (psArea->start.sX > psArea->end.sX) && 
           (psArea->start.sY > psArea->end.sY);
}

void vAreasSwapXY(sArea *const _a)
{
    short copy = _a->start.sX;
    _a->start.sX = _a->start.sY;
    _a->start.sY = copy;

    copy = _a->end.sX;
    _a->end.sX = _a->end.sY;
    _a->end.sY = copy;
}

int32_t iAreaSplit(sArea *const _old, sArea *_new, eGuiEnum split)
{
    *_new = *_old;

    switch (split)
    {
    case AREA_SIDE_LEFT:
    {
        _new->end.sX = _old->end.sX >> 1U;
        _old->start.sX = _new->end.sX;
    }
    case AREA_SIDE_RIGHT:
    {
        _old->end.sX = _new->end.sX >> 1U;
        _new->start.sX = _new->end.sX;
    }
    case AREA_SIDE_TOP:
    {
        _old->end.sY = _new->end.sY >> 1U;
        _new->start.sY = _new->end.sY;
    }
    case AREA_SIDE_BOTTOM:
    {
        _old->end.sY = _new->end.sY >> 1U;
        _new->start.sY = _new->end.sY;
    }
    default:
    {
        return -1;
    }
    }
    return 0;
}

short sAreaWidth(const sArea *const area)
{
    assert(area->end.sX >= area->start.sX);
    return area->end.sX - area->start.sX;
}
short sAreaHeight(const sArea *const area)
{
    assert(area->end.sY >= area->start.sY);
    return area->end.sY - area->start.sY;
}