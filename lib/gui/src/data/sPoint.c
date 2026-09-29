#include <gPort.h>
#include <sPoint.h>
#include <stddef.h>

int32_t iPointCheckSumX(sPos *psPoint, short pix)
{
    if (psPoint->sX + pix < (short)0)
    {
        return -1;
    }
    return 0;
}

int32_t iPointCheckSumY(sPos *psPoint, short pix)
{
    if (psPoint->sY + pix < (short)0)
    {
        return -1;
    }
    return 0;
}

int32_t iPointAdjustX(sPos *psPoint, short pix)
{
    if (!iPointCheckSumX(psPoint, pix))
    {
        psPoint->sX += pix;
        return 0;
    }
    return -1;
}

int32_t iPointAdjustY(sPos *psPoint, short pix)
{
    if (!iPointCheckSumY(psPoint, pix))
    {
        psPoint->sY += pix;
        return 0;
    }
    return -1;
}

int32_t iPointSetX(sPos *psPoint, short pix)
{
    if (pix < (short)0)
    {
        return -1;
    }
    psPoint->sX = pix;
    return 0;
}

int32_t iPointSetY(sPos *psPoint, short pix)
{
    if (pix < (short)0)
    {
        return -1;
    }
    psPoint->sY = pix;
    return 0;
}

sPos sPointNew(short x, short y)
{
    sPos ret = {.sX = x, .sY = y};
    return ret;
}