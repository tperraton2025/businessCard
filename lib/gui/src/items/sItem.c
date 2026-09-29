#include <gPort.h>
#include <core_assert.h>
#include <sItem.h>

int32_t iItemDrawString(sItem *psItem,
                    sArea *sArea,
                    struct sString *psString)
{
    int32_t ret = 0;

    struct sBuf *pvBuffer = NULL;

    if (!psItem || !sArea || !psString)
    {
        ret = -1;
    }
    if (!ret)
    {
        ret = iLcdSetArea(psItem->psLcd, sArea);
    }
    if (!ret)
    {
        ret = iRenderSetArea(psItem->psRender, sArea);
    }
    if (!ret)
    {
        ret = iRenderAcquirePixBuff(psItem->psRender, &pvBuffer);
    }
    if (!ret)
    {
        ret = iRenderString(psItem->psRender, psString);
    }
    if (!ret)
    {
        ret = iLcdUpload(psItem->psLcd, pvBuffer, eLCD_RAMW_MODE_STRT);
    }

    return ret;
}

int32_t iItemFillArea(sItem *psItem, const sArea *area, cpsRgb cpsRgb)
{
    int32_t ret = 0;
    struct sBuf *pvBuffer = NULL;

    if (!psItem || !area || !cpsRgb)
    {
        ret = -1;
    }
    
    ret = iAreasSanityCheck(area);

#if (GUI_TRANSMIT_ASYNC == GUI_TRANSMIT_MODE)
    ulTaskNotifyTake(pdTRUE, 0);
#endif
    if (!ret)
    {
        ret = iLcdSetArea(psItem->psLcd, area);
    }
    if (!ret)
    {
        ret = iRenderAcquirePixBuff(psItem->psRender, &pvBuffer);
    }
    if (!ret)
    {
        ret = iRenderFillBuffer(psItem->psRender, cpsRgb);
    }
    if (!ret)
    {
        ret = iLcdUpload(psItem->psLcd, pvBuffer, eLCD_RAMW_MODE_STRT);
    }
    while (uiRemainingBytes(psItem->psLcd) && !ret)
    {
        ret = iLcdUpload(psItem->psLcd, pvBuffer, eLCD_RAMW_MODE_CONT);
    }

    return ret;
}

int32_t iItemDrawWindow(psItem psItem,
                    short sThick,
                    const sRgb *sRgbF,
                    const sRgb *sRgbB)
{
    if (sRgbB)
    {
        sArea line = psItem->sArea;
        iAreaShrink(&line, sThick);
        assert(!iItemFillArea(psItem, &line, sRgbB)); /* filling */
    }

    sArea line = psItem->sArea;
    line.end.sY = line.start.sY + sThick;
    assert(!iItemFillArea(psItem, &line, sRgbF)); /* top line */

    line.start.sY = psItem->sArea.end.sY - sThick;
    line.end.sY = psItem->sArea.end.sY;
    assert(!iItemFillArea(psItem, &line, sRgbF)); /* bottom line */

    line = psItem->sArea;
    line.end.sX = psItem->sArea.start.sX + sThick;
    assert(!iItemFillArea(psItem, &line, sRgbF)); /* left line */

    line = psItem->sArea;
    line.start.sX = psItem->sArea.end.sX - sThick;
    assert(!iItemFillArea(psItem, &line, sRgbF)); /* right line */

    return 0;
}

int32_t iItemMove(sItem *pvItm, short sMvX, short sMvY)
{
    sArea *psArea = &pvItm->sArea;

    iAreaMove(psArea, sMvX, sMvY);
    pvItm->sPos = sPointNew(psArea->start.sX, psArea->start.sY);
    return 0;
}

int32_t iItemSetWindow(sItem *pvItm, sArea *psArea)
{
    if(psArea)
    {
        if (!iAreasSanityCheck(psArea))
        {
            pvItm->sArea = *psArea;
            return 0;
        }
        return -1;
    }
    return -1;
}

int32_t iItemGetWindow(sItem *pvItm, sArea *psArea)
{
    *psArea = pvItm->sArea;
    return 0;
}

int32_t iItemResize(sItem *pvItm, sPos size)
{
    sArea *sAreaItm = &pvItm->sArea;

    assert(!iAreaResize(sAreaItm, size));
    assert(!iAreaResize(sAreaItm, size));

    pvItm->sPos.sX = sAreaItm->start.sX;
    pvItm->sPos.sY = sAreaItm->start.sY;
    return 0;
}
