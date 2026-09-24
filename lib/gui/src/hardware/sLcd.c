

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

void *pvLcdGetPixBuff(void *pslcd)
{
    assert(pslcd);
    psLcd lcd = (psLcd)pslcd;

    sPixBuf *pixbuf = (sPixBuf *)pvRingBufPeek(lcd->pixBuffs, lcd->ucCurBuf);

#if (GUI_TRANSMIT_ASYNC == GUI_TRANSMIT_MODE)
    if (eBUFFER_MODE_ALTR == lcd->ucBufUse &&
        eBUFFER_STATUS_READY != pixbuf->status)
    {
        ulTaskNotifyTake(pdFALSE, HAL_MAX_DELAY);
    }
#endif

    pixbuf->status = eBUFFER_STATUS_READY;
    return (void *)pixbuf;
}

int iPixBufEdit(void *pslcd,
                void *const buffer,
                cpsRgb fColor,
                const sPoint pos)
{
    psLcd lcd = (psLcd)pslcd;
    sPixBuf *pixbuf = (sPixBuf *)buffer;

    unsigned char *pcBuf = pucBufData(pixbuf->buf);
    unsigned int uiPixLine = sAreaWidth(&lcd->refresh.area);

    // assert(pos.y <= lcd->pixBuffsDim.y);
    // assert(pos.x <= lcd->pixBuffsDim.x);

    unsigned int uiPixOff = ((pos.x + (pos.y * uiPixLine)));

    // TODO : iPixBufEdit must ensure boundary but
    // TODO : also prevent wild accesses

    return lcd->formatter->encode(fColor, pcBuf, uiPixOff);
}

int iLcdUpload(void *pslcd, void *const psPixB)
{
    assert(pslcd && psPixB);

    psLcd lcd = (psLcd)pslcd;
    sPixBuf *pixbuf = (sPixBuf *)psPixB;
    unsigned char *data = pucBufData(pixbuf->buf);

    assert(eBUFFER_STATUS_TRANSMITTING != pixbuf->payload);
    pixbuf->status = eBUFFER_STATUS_TRANSMITTING;

    drvUpload upload = eLCD_RAMW_MODE_STRT ==
                               lcd->ucRamWrM
                           ? lcd->funcs.upload
                           : lcd->funcs.uploadCont;

    assert(pixbuf->payload);
    assert(!upload(data, pixbuf->payload));

    pixbuf->payload = MIN(uiRemainingBytes(lcd), pixbuf->payload);
    lcd->refresh.bytesDone += pixbuf->payload;

    if (eBUFFER_MODE_ALTR == lcd->ucBufUse)
    {
        lcd->ucCurBuf += 1;
    }

    return 0;
}

int iLcdMaxPayload(void *pslcd, void *const psPixB)
{
    assert(pslcd && psPixB);
    sPixBuf *pixbuf = (sPixBuf *)psPixB;

    pixbuf->payload += usBufSize(pixbuf->buf);
    return 0;
}

int iLcdAddPayload(void *pslcd, void *const psPixB, unsigned int inc)
{
    assert(pslcd && psPixB);

    sPixBuf *pixbuf = (sPixBuf *)psPixB;

    assert(usBufSize(pixbuf->buf) >= pixbuf->payload + inc);
    pixbuf->payload += inc;
    return 0;
}

int iLcdResetPayload(void *pslcd, void *const psPixB)
{
    assert(pslcd);
    assert(psPixB);

    sPixBuf *pixbuf = (sPixBuf *)psPixB;

    pixbuf->payload = 0;
    return 0;
}

int iPixBufSetMode(void *pslcd,
                   const eGuiEnum mode)
{
    assert(pslcd);
    assert(eBUFFER_MODE_FIRST <= mode);
    assert(eBUFFER_MODE_LAST > mode);

    psLcd lcd = (psLcd)pslcd;
    lcd->ucBufUse = mode;

    return 0;
}

int iLcdSetRamMode(void *pslcd, const eGuiEnum mode)
{
    assert(pslcd);
    assert(eLCD_RAMW_MODE_FIRST <= mode);
    assert(eLCD_RAMW_MODE_LAST > mode);

    psLcd lcd = (psLcd)pslcd;
    lcd->ucRamWrM = mode;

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

int iInitLcdDriver(void *pLcd,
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
    lcd->formatter = frmt;

    lcd->ucRamWrM = eLCD_RAMW_MODE_FIRST;
    lcd->ucBufUse = eBUFFER_MODE_FIRST;

    lcd->refresh.area = lcd->funcs.getAreaFull(lcd->driver);

    lcd->pixBuffsDim.x = sAreaWidth(&lcd->refresh.area);
    lcd->pixBuffsDim.y = 1;

    unsigned int size = 0;
    unsigned int buffIncInBytes = (lcd->pixBuffsDim.x * pixelBitCount(frmt->format)) >> 3;

    for (size = 0;
         size < maxBufSize;
         size += buffIncInBytes)
    {
        lcd->pixBuffsDim.y += 1;
    }

    lcd->refresh.area.end.y = lcd->refresh.area.start.y + lcd->pixBuffsDim.y;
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

    assert(area->start.x < area->end.x);
    assert(area->start.y < area->end.y);

    lcd->refresh.area = *area;
    lcd->refresh.bytesTotl = fullScreenByteCount(sAreaHeight(area),
                                                 sAreaWidth(area),
                                                 lcd->formatter->format);
    lcd->refresh.bytesDone = 0;
    assert(!lcd->funcs.setArea(lcd->driver, area));

    return 0;
}

unsigned int uiRefreshedBytes(void *pslcd)
{
    psLcd lcd = (psLcd)pslcd;
    return lcd->refresh.bytesDone = 0;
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
