

#include <fonts.h>
#include <gPort.h>
#include <sBuf.h>
#include <sLcd.h>
#include <sRgb.h>

#include <gutil.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef int (*drvInit)(void *, void *);

int iLcdGetPixBuff(psLcd pslcd)
{
    assert(pslcd);

    pslcd->psPixBufCur = (sPixBuf *)pvRingBufPeek(pslcd->pixBuffs,
                                                  pslcd->ucCurBuf);
#if (GUI_TRANSMIT_ASYNC == GUI_TRANSMIT_MODE)
    if (eBUFFER_MODE_ALTR == lcd->ucBufUse &&
        eBUFFER_STATUS_READY != pixbuf->status)
    {
        ulTaskNotifyTake(pdFALSE, HAL_MAX_DELAY);
    }
#endif
    pslcd->psPixBufCur->status = eBUFFER_STATUS_READY;
    pslcd->psPixBufCur->payload = 0U;

    return 0;
}

int iLcdEditPixel(psLcd pslcd, cpsRgb fColor)
{
    sPixBuf *pixbuf = (sPixBuf *)pslcd->psPixBufCur;

    unsigned char *pcBuf = pucBufData(pixbuf->buf);

    // TODO : iLcdEditPixel must ensure boundary but
    // TODO : also prevent wild accesses

    unsigned int iBytesWritten = pslcd->psRgbFrm->encode(fColor,
                                                         pcBuf,
                                                         pixbuf->payload);
    pixbuf->payload += iBytesWritten;
    assert(pixbuf->payload <= usBufSize(pixbuf->buf));

    return iBytesWritten;
}

int iLcdFillBuffer(psLcd pslcd, cpsRgb fColor)
{
    for (unsigned int ii = 0;
         ii < usBufSize(pslcd->psPixBufCur->buf) &&
         ii < pslcd->refresh.bytesTotl;)
    {
        ii += iLcdEditPixel(pslcd, fColor);
    }

    return 0;
}

int iLcdUpload(psLcd pslcd, eGuiEnum mode)
{
    assert(pslcd);
    assert(mode >= eLCD_RAMW_MODE_FIRST);
    assert(mode < eLCD_RAMW_MODE_LAST);

    sPixBuf *pixbuf = (sPixBuf *)pslcd->psPixBufCur;
    unsigned char *data = pucBufData(pixbuf->buf);

    // assert(eBUFFER_STATUS_TRANSMITTING != pixbuf->status);
    pixbuf->status = eBUFFER_STATUS_TRANSMITTING;

    drvUpload upload = eLCD_RAMW_MODE_STRT == mode
                           ? pslcd->funcs.upload
                           : pslcd->funcs.uploadCont;

    pixbuf->payload = MIN(uiRemainingBytes(pslcd), pixbuf->payload);
    pslcd->refresh.bytesDone += pixbuf->payload;

    assert(pixbuf->payload);
    assert(!upload(data, pixbuf->payload));

    if (eBUFFER_MODE_ALTR == pslcd->ucBufUse)
    {
        pslcd->ucCurBuf += 1;
    }

    return 0;
}

sPixBuf *sPixBufNew(unsigned int size)
{
    assert(size);

    sPixBuf *newbuf = malloc(sizeof(sPixBuf));

    assert(newbuf);
    memset(newbuf, 0, sizeof(sizeof(sPixBuf)));

    newbuf->buf = psBufNew(size);
    assert(newbuf->buf);

    newbuf->status = eBUFFER_STATUS_READY;

    return newbuf;
}

int iLcdInit(void *pLcd,
             drvInit init,
             psRgbFrm frmt,
             const unsigned int maxBufSize)
{
    struct sLcd *lcd = (struct sLcd *)pLcd;

    assert(!init(lcd->driver, &lcd->funcs));

    for (void *ii = &lcd->funcs;
         ii < ((void *)&lcd->funcs) + (sizeof(struct sLcdm) / sizeof(void *));
         ii++)
    {
        assert(ii);
    }

    lcd->ucCurBuf = 0U;
    lcd->ucBufCnt = 1U;
    lcd->psRgbFrm = frmt;

    lcd->ucBufUse = eBUFFER_MODE_CONT;

    lcd->refresh.area = lcd->funcs.getAreaFull(lcd->driver);

    lcd->pixBuffsDim.sX = sAreaWidth(&lcd->refresh.area);
    lcd->pixBuffsDim.sY = 0;

    unsigned int size;
    unsigned int buffIncInBytes = (lcd->pixBuffsDim.sX * uiPixelSizeInBytes(frmt->format)) >> 3;

    for (size = 0;
         size < maxBufSize;
         size += buffIncInBytes)
    {
        lcd->pixBuffsDim.sY += 1;
    }

    lcd->refresh.area.end.sY = lcd->refresh.area.start.sY + lcd->pixBuffsDim.sY;
    lcd->pixBuffs = psRingBufNew(lcd->ucBufCnt);

    assert(!lcd->funcs.setFmt(frmt->format));
    assert(lcd->pixBuffs);

    for (unsigned int ii = 0; ii < lcd->ucBufCnt; ii++)
    {
        iRingBufPushFront(lcd->pixBuffs,
                          (void *)sPixBufNew(size));
    }

    return 0;
}

int iLcdScroll(void *pslcd, short scroll)
{
    psLcd lcd = (psLcd)pslcd;
    return lcd->funcs.scroll(lcd->driver, scroll);
}

int iLcdSetArea(void *pslcd, const sArea *const area)
{
    psLcd lcd = (psLcd)pslcd;

    if ((area->start.sX > area->end.sX) ||
        (area->start.sY > area->end.sY))
    {
        return -1;
    }
    lcd->refresh.area = *area;
    lcd->refresh.bytesDone = 0;
    lcd->refresh.bytesTotl = uiAreaSizeInBytes(sAreaHeight(area),
                                               sAreaWidth(area),
                                               lcd->psRgbFrm->format);
    return lcd->funcs.setArea(lcd->driver, area);
}

unsigned int uiRemainingBytes(void *pslcd)
{
    psLcd lcd = (psLcd)pslcd;
    assert(lcd->refresh.bytesTotl >= lcd->refresh.bytesDone);
    return lcd->refresh.bytesTotl - lcd->refresh.bytesDone;
}

int iLcdResetArea(void *pslcd)
{
    psLcd lcd = (psLcd)pslcd;

    sArea area = lcd->funcs.getAreaFull(lcd->driver);
    iLcdSetArea(pslcd, &area);

    return 0;
}

sArea sAreaLcdGetFull(void *pslcd)
{
    psLcd lcd = (psLcd)pslcd;

    sArea area = lcd->funcs.getAreaFull(lcd->driver);

    return area;
}

sArea sAreaLcdGetActiveArea(void *pslcd)
{
    psLcd lcd = (psLcd)pslcd;
    return lcd->funcs.getArea(lcd->driver);
}
