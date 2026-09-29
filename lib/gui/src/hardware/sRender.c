#include <enum.h>
#include <gPort.h>
#include <core_assert.h>

#include <fonts.h>
#include <sBuf.h>
#include <sRender.h>
#include <sString.h>

#include <stdint.h>
#include <string.h>


typedef struct
{
    struct sBuf *buf;
    eGuiEnum status;
} sPixBuf;

typedef struct sRender
{
    eGuiEnum eItem;
    sPos sPointCursor;
    sArea sArea;

    const sFont *sFontUsed;
    const sRgb *sRgbFrntColor;
    const sRgb *sRgbBackColor;

    uint8_t ucCurBuf;
    uint8_t ucBufCnt;
    eGuiEnum ucBufUse;

    psRingBuf psRingBuf;
    sPos sPoinBufDim;
    sPixBuf *psPixBufCur;
    psRgbFrm psRgbFrm;

} sRender;

int32_t iRenderEditNextPixel(psRender, const sRgb *);
int32_t iRenderEditPixelAt(struct sRender *, const sRgb *, uint32_t);

sPixBuf *sPixelBufferNew(uint32_t size)
{
    assert(size);

    sPixBuf *psNewBuf = malloc(sizeof(sPixBuf));

    assert(psNewBuf);
    memset(psNewBuf, 0, sizeof(sizeof(sPixBuf)));

    psNewBuf->buf = psBufNew(size);
    assert(psNewBuf->buf);

    psNewBuf->status = eBUFFER_STATUS_READY;

    return psNewBuf;
}

int32_t iRenderEditPixelAt(struct sRender *psRender, const sRgb *psRgb, uint32_t uiPixOff)
{
    sPixBuf *psPixBuf = (sPixBuf *)psRender->psPixBufCur;

    uint32_t *uiLoad = uiBufLoad(psPixBuf->buf);
    uint32_t *uiSize = uiBufSize(psPixBuf->buf);
    uint8_t *pucData = pucBufData(psPixBuf->buf);

    uint32_t iBytesWritten = psRender->psRgbFrm->encode(psRgb,
                                                            pucData,
                                                            uiPixOff);
    *uiLoad += iBytesWritten;

    assert(*uiLoad <= *uiSize);

    return iBytesWritten;
}

int32_t iRenderEditNextPixel(struct sRender *psRender, const sRgb *psRgb)
{
    sPixBuf *psPixBuf = (sPixBuf *)psRender->psPixBufCur;

    uint32_t *uiLoad = uiBufLoad(psPixBuf->buf);
    uint32_t *uiSize = uiBufSize(psPixBuf->buf);
    uint8_t *pucData = pucBufData(psPixBuf->buf);

    uint32_t iBytesWritten = psRender->psRgbFrm->encode(psRgb,
                                                            pucData,
                                                            *uiLoad);
    *uiLoad += iBytesWritten;

    assert(*uiLoad <= *uiSize);

    return iBytesWritten;
}

int32_t iRenderFillBuffer(struct sRender *psRender, const sRgb *psRgb)
{
    uint32_t *uiLoad = uiBufLoad(psRender->psPixBufCur->buf);

    for (; *uiLoad < *uiBufSize(psRender->psPixBufCur->buf);)
    {
        iRenderEditNextPixel(psRender, psRgb);
    }

    return 0;
}

int32_t iRenderChar(psRender psRender, const char chr)
{
    const uint8_t *lookup = psRender->sFontUsed->get(chr);

    if (lookup)
    {
        const sRgb *color = NULL;

        for (uint32_t line = 0; line < psRender->sFontUsed->usHeight; line++)
        {
            for (uint32_t coln = 0; coln < psRender->sFontUsed->usWidth; coln++)
            {
                color = (lookup[line] << coln) & 0x80 ? psRender->sRgbFrntColor : psRender->sRgbBackColor;

                iRenderEditNextPixel(psRender, color);
            }
        }
        return 0;
    }
    return -1;
}

int32_t iRenderString(psRender psRender, struct sString *psString)
{
    for (uint32_t ii = 0; ii < uiStringLen(psString); ii++)
    {
        const uint8_t *lookup = psRender->sFontUsed->get(sStringData(psString)[ii]);

        if (lookup)
        {
            const sRgb *color = NULL;

            for (uint32_t line = 0;
                 line < psRender->sFontUsed->usHeight;
                 line++)
            {
                for (uint32_t coln = 0;
                     coln < psRender->sFontUsed->usWidth;
                     coln++)
                {
                    color = (lookup[line] << coln) & 0x80 ? psRender->sRgbFrntColor : psRender->sRgbBackColor;

                    uint32_t uiCharOff = ii * psRender->sFontUsed->usWidth + coln;
                    uint32_t uiLineOff = line * sAreaWidth(&psRender->sArea);

                    iRenderEditPixelAt(psRender, color, (uiCharOff + uiLineOff) * psRender->psRgbFrm->uiBppx);
                }
            }
        }
    }
    return 0;
}

int32_t iRenderAcquirePixBuff(psRender psRender, struct sBuf **pvBuff)
{
    assert(psRender);
    sPixBuf *sPixelBuffer = (sPixBuf *)pvRingBufPeek(psRender->psRingBuf,
                                                     psRender->ucCurBuf);

    psRender->psPixBufCur = sPixelBuffer;
    sPixelBuffer->status = eBUFFER_STATUS_READY;

    *uiBufLoad(sPixelBuffer->buf) = 0U;

    if (pvBuff)
    {
        *pvBuff = sPixelBuffer->buf;
    }

    return 0;
}

int32_t iRenderSetFColor(psRender psRender, const sRgb *psRgb)
{
    if (!psRgb)
        return -1;

    psRender->sRgbFrntColor = psRgb;
    return 0;
}

int32_t iRenderSetBColor(psRender psRender, const sRgb *psRgb)
{
    if (!psRgb)
        return -1;

    psRender->sRgbBackColor = psRgb;
    return 0;
}

int32_t iRenderSetArea(psRender psRender, const sArea *psArea)
{
    psRender->sArea = *psArea;
    return 0;
}

psRender psRenderNew(const sArea *sAreaDisp,
                     psRgbFrm psRgbFrm,
                     uint32_t uiMaxBufSize)
{
    psRender ret = malloc(sizeof(struct sRender));
    memset(ret, 0, sizeof(struct sRender));

    uint32_t size;
    uint32_t buffIncInBytes = (sAreaDisp->end.sX * psRgbFrm->uiBppx);

    ret->sPoinBufDim.sX = sAreaDisp->end.sX;

    for (size = 0;
         size < uiMaxBufSize;
         size += buffIncInBytes)
    {
        ret->sPoinBufDim.sY += 1;
    }

    ret->ucBufCnt = 1;
    ret->sArea = *sAreaDisp;
    ret->psRgbFrm = psRgbFrm;
    ret->psRingBuf = psRingBufNew(ret->ucBufCnt);
    ret->sFontUsed = psFontGetDefault();

    assert(ret->psRingBuf);

    for (uint32_t ii = 0; ii < ret->ucBufCnt; ii++)
    {
        iRingBufPushFront(ret->psRingBuf,
                          (void *)sPixelBufferNew(size));
    }

    ret->sRgbFrntColor = &wte;
    ret->sRgbBackColor = &blk;

    return ret;
}