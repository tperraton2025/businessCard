#include <gPort.h>
#include <sPoint.h>
#include <stddef.h>

int iPointCheckSumX(sPoint *psPoint, short pix)
{
    if (psPoint->sX + pix < (short)0)
    {
        assert(0);
        return -1;
    }
    return 0;
}

int iPointCheckSumY(sPoint *psPoint, short pix)
{
    if (psPoint->sY + pix < (short)0)
    {
        assert(0);
        return -1;
    }
    return 0;
}

int iPointAdjustX(sPoint *psPoint, short pix)
{
    if (!iPointCheckSumX(psPoint, pix))
    {
        psPoint->sX += pix;
        return 0;
    }
    assert(0);
    return -1;
}

int iPointAdjustY(sPoint *psPoint, short pix)
{
    if (!iPointCheckSumY(psPoint, pix))
    {
        psPoint->sY += pix;
        return 0;
    }
    assert(0);
    return -1;
}

int iPointSetX(sPoint *psPoint, short pix)
{
    if (pix < (short)0)
    {
        assert(0);
        return -1;
    }
    psPoint->sX = pix;
    return 0;
}

int iPointSetY(sPoint *psPoint, short pix)
{
    if (pix < (short)0)
    {

        assert(0);
        return -1;
    }
    psPoint->sY = pix;
    return 0;
}

sPoint sPointNew(short x, short y)
{
    sPoint ret = {.sX = x, .sY = y};
    return ret;
}