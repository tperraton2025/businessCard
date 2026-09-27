#include <gPort.h>
#include <runtime.h>
#include <sArea.h>
#include <sClock.h>
#include <sGui.h>
#include <sItem.h>
#include <sRgb.h>
#include <rtc.h>

#include <sBuf.h>
#include <sPoint.h>
#include <sString.h>
#include <stdio.h>
#include <string.h>

#include <ansi.h>
#include <fonts.h>
#include <gutil.h>

typedef struct sClk
{
    sItem sItem;

    short sThick;
    sArea sAreaString;

    const sFont *sFontUsed;
    const sRgb *cpsRgbFrnt;
    const sRgb *cpsRgbBack;

    char cSec;
    char cMin;
    char cHrs;

    psString sString;
} sClk;

#define TIME_DEF "00:00:00"
#define TIME_FRM "%.2u:%.2u:%.2u"

static char time[32];

int iClockDrawString(struct sClk *psClk, struct sString *psString);
int iClockDraw(void *pvItm);

unsigned int iClockFlush(struct sClk *psClk);
sArea iClockGetStringArea(struct sClk *psClk);

int iClockTick(struct sClk *psClk)
{
    if (!psClk)
        return -1;

    psClk->cSec += 1;
    if (psClk->cSec == 60)
    {
        psClk->cMin += 1;
        if (psClk->cMin == 60)
        {
            psClk->cHrs += 1;
            if (psClk->cHrs == 24)
            {
                psClk->cHrs = 0;
            }
            psClk->cMin = 0;
        }
        psClk->cSec = 0;
    }

    sprintf(time, TIME_FRM, psClk->cHrs, psClk->cMin, psClk->cSec);

    iStringClear(psClk->sString);
    iStringAppend(psClk->sString, time);

    iClockDraw(psClk);

    return 0;
}

sArea iClockGetStringArea(struct sClk *psClk)
{
    sArea sAreaForChr = {0};
    const sFont *sFontUsed = psClk->sFontUsed;

    short sXStart = psClk->sItem.sPos.sX + sFontUsed->usWidth;
    short sYStart = psClk->sItem.sPos.sY + sFontUsed->usHeight;

    if ((sXStart < (short)0) ||
        (sYStart < (short)0))
    {
        assert(0);
        return sAreaForChr;
    }

    sAreaForChr.start.sX = sXStart;
    sAreaForChr.start.sY = sYStart;

    sAreaForChr.end.sX = sAreaForChr.start.sX +
                         sFontUsed->usWidth * uiStringLen(psClk->sString);
    sAreaForChr.end.sY = sAreaForChr.start.sY + sFontUsed->usHeight;

    return sAreaForChr;
}

sArea iClockGetWindowArea(struct sClk *psClk)
{
    sArea sAreaForChr = {0};
    const sFont *sFontUsed = psClk->sFontUsed;

    sAreaForChr.start.sX = psClk->sItem.sPos.sX;
    sAreaForChr.start.sY = psClk->sItem.sPos.sY;

    if ((sAreaForChr.start.sX < (short)0) ||
        (sAreaForChr.start.sY < (short)0))
    {
        assert(0);
        return sAreaForChr;
    }

    sAreaForChr.end.sX = sAreaForChr.start.sX +
                         sFontUsed->usWidth * (uiStringLen(psClk->sString) + 2) +
                         psClk->sThick;

    sAreaForChr.end.sY = sAreaForChr.start.sY +
                         3 * sFontUsed->usHeight +
                         psClk->sThick;

    return sAreaForChr;
}

int iClockDrawString(struct sClk *psClk, struct sString *psString)
{
    iRenderSetFColor(psClk->sItem.psRender, psClk->cpsRgbFrnt);
    iRenderSetBColor(psClk->sItem.psRender, psClk->cpsRgbBack);

    return iItemDrawString(&psClk->sItem, &psClk->sAreaString, psString);
}

int iClockDraw(void *pvItm)
{
    struct sClk *psClk = (sClk *)pvItm;

    assert(eGUI_ITEM_CLCK == psClk->sItem.type);

    iItemDrawWindow(&psClk->sItem,
                    psClk->sThick,
                    psClk->cpsRgbFrnt,
                    psClk->cpsRgbBack);

    iClockDrawString(psClk, psClk->sString);

    return 0;
}

void *psClkNew(struct sItem *psItem)
{
    struct sClk *psClk = malloc(sizeof(sClk));
    memset(psClk, 0, sizeof(sClk));

    memcpy(&psClk->sItem, psItem, sizeof(struct sItem));

    psClk->sItem.type = eGUI_ITEM_CLCK;

    psClk->sThick = 2;
    psClk->sFontUsed = psFontGetDefault();
    psClk->cpsRgbBack = &blk;
    psClk->cpsRgbFrnt = &wte;

    psClk->sString = psStringNew(TIME_DEF, 0);
    assert(psClk->sString);

    sArea area = iClockGetWindowArea(psClk);
    assert(!iItemSetWindow(&psClk->sItem, &area));

    area = iClockGetStringArea(psClk);
    psClk->sAreaString = area;

    iClockDraw(psClk);

    return (void *)psClk;
}

void vClckFree(void *pvItm)
{
    struct sClk *psClk = (sClk *)pvItm;
    free(psClk);
}