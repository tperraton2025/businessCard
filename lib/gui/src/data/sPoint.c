#include <gPort.h>
#include <sPoint.h>
#include <stddef.h>

int iPointCheckSumX(sPoint *point, short pix)
{
    if (point->x + pix < (short)0)
    {
        assert(0);
        return -1;
    }
    return 0;
}

int iPointCheckSumY(sPoint *point, short pix)
{
    if (point->y + pix < (short)0)
    {
        assert(0);
        return -1;
    }
    return 0;
}

int iPointAdjustX(sPoint *point, short pix)
{
    if (!iPointCheckSumX(point, pix))
    {
        point->x += pix;
        return 0;
    }
    assert(0);
    return -1;
}

int iPointAdjustY(sPoint *point, short pix)
{
    if (!iPointCheckSumY(point, pix))
    {
        point->y += pix;
        return 0;
    }
    assert(0);
    return -1;
}

int iPointSetX(sPoint *point, short pix)
{
    if (pix < (short)0)
    {

        assert(0);
        return -1;
    }
    point->x = pix;
    return 0;
}

int iPointSetY(sPoint *point, short pix)
{
    if (pix < (short)0)
    {

        assert(0);
        return -1;
    }
    point->y = pix;
    return 0;
}

sPoint sPointNew(short x, short y)
{
    sPoint ret = {.x = x, .y = y};
    return ret;
}