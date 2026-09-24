#include <gPort.h>
#include <sArea.h>
#include <sPoint.h>

int iAreaExpand(sArea *frm,
                short pix)
{
    if (iPointCheckSumX(&frm->start, pix) ||
        iPointCheckSumX(&frm->end, pix) ||
        iPointCheckSumY(&frm->start, pix) ||
        iPointCheckSumY(&frm->end, pix))
    {
        return -1;
    }
    iPointAdjustX(&frm->start, pix);
    iPointAdjustX(&frm->end, pix);
    iPointAdjustY(&frm->start, pix);
    iPointAdjustY(&frm->end, pix);
    return 0;
}

int iAreaMove(sArea *frm,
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

int iAreaResize(sArea *frm,
                sPoint size)
{
    return iAreaSet(frm, sPointNew(frm->start.x, frm->start.y), size);
}

int iAreaSet(sArea *frm, sPoint point, sPoint size)
{
    if (iPointCheckSumX(&point, size.x) ||
        iPointCheckSumX(&point, 0) ||
        iPointCheckSumY(&point, size.y) ||
        iPointCheckSumY(&point, 0))
    {
        return -1;
    }
    iPointSetX(&frm->start, point.x);
    iPointSetX(&frm->end, point.x + size.x);
    iPointSetY(&frm->start, point.y);
    iPointSetY(&frm->end, point.y + size.y);
    return 0;
}

int iAreaShrink(sArea *frm, short pix)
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

int isPointInsideArea(const sArea *const area, const sPoint *const point)
{
    return (point->x >= area->start.x) &&
           (point->x <= area->end.x) &&
           (point->y >= area->start.y) &&
           (point->y <= area->end.y);
}

int iAreaInsideArea(const sArea *const container, const sArea *const contained)
{
    return isPointInsideArea(container, &contained->end) &&
           isPointInsideArea(container, &contained->start);
}

int iAreasEqual(const sArea *const _a, const sArea *const _b)
{
    return (_a->start.x == _b->start.x) &&
           (_a->end.x == _b->end.x) &&
           (_a->start.y == _b->start.y) &&
           (_a->end.y == _b->end.y);
}

void vAreasSwapXY(sArea *const _a)
{
    short copy = _a->start.x;
    _a->start.x = _a->start.y;
    _a->start.y = copy;

    copy = _a->end.x;
    _a->end.x = _a->end.y;
    _a->end.y = copy;
}

int iAreaSplit(sArea *const _old, sArea *_new, eGuiEnum split)
{
    *_new = *_old;

    switch (split)
    {
    case AREA_SIDE_LEFT:
    {
        _new->end.x = _old->end.x >> 1U;
        _old->start.x = _new->end.x;
    }
    case AREA_SIDE_RIGHT:
    {
        _old->end.x = _new->end.x >> 1U;
        _new->start.x = _new->end.x;
    }
    case AREA_SIDE_TOP:
    {
        _old->end.y = _new->end.y >> 1U;
        _new->start.y = _new->end.y;
    }
    case AREA_SIDE_BOTTOM:
    {
        _old->end.y = _new->end.y >> 1U;
        _new->start.y = _new->end.y;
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
    assert(area->end.x >= area->start.x);
    return area->end.x - area->start.x;
}
short sAreaHeight(const sArea *const area)
{
    assert(area->end.y >= area->start.y);
    return area->end.y - area->start.y;
}