#include <enum.h>
#include <fonts.h>
#include <gPort.h>
#include <sBuf.h>
#include <sRender.h>
#include <sString.h>
#include <string.h>
#include <core_assert.h>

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

    unsigned char ucCurBuf;
    unsigned char ucBufCnt;
    eGuiEnum ucBufUse;

    psRingBuf psRingBuf;
    sPos sPoinBufDim;
    sPixBuf *psPixBufCur;
    psRgbFrm psRgbFrm;

} sRender;

int iRenderEditNextPixel(psRender, const sRgb *);
int iRenderEditPixelAt(struct sRender *, const sRgb *, unsigned int);

sPixBuf *sPixelBufferNew(unsigned int size)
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

int iRenderEditPixelAt(struct sRender *psRender, const sRgb *psRgb, unsigned int uiPixOff)
{
    sPixBuf *psPixBuf = (sPixBuf *)psRender->psPixBufCur;

    unsigned int *uiLoad = uiBufLoad(psPixBuf->buf);
    unsigned int *uiSize = uiBufSize(psPixBuf->buf);
    unsigned char *pucData = pucBufData(psPixBuf->buf);

    unsigned int iBytesWritten = psRender->psRgbFrm->encode(psRgb,
                                                            pucData,
                                                            uiPixOff);
    *uiLoad += iBytesWritten;

    assert(*uiLoad <= *uiSize);

    return iBytesWritten;
}

int iRenderEditNextPixel(struct sRender *psRender, const sRgb *psRgb)
{
    sPixBuf *psPixBuf = (sPixBuf *)psRender->psPixBufCur;

    unsigned int *uiLoad = uiBufLoad(psPixBuf->buf);
    unsigned int *uiSize = uiBufSize(psPixBuf->buf);
    unsigned char *pucData = pucBufData(psPixBuf->buf);

    unsigned int iBytesWritten = psRender->psRgbFrm->encode(psRgb,
                                                            pucData,
                                                            *uiLoad);
    *uiLoad += iBytesWritten;

    assert(*uiLoad <= *uiSize);

    return iBytesWritten;
}

int iRenderFillBuffer(struct sRender *psRender, const sRgb *psRgb)
{
    unsigned int *uiLoad = uiBufLoad(psRender->psPixBufCur->buf);

    for (; *uiLoad < *uiBufSize(psRender->psPixBufCur->buf);)
    {
        iRenderEditNextPixel(psRender, psRgb);
    }

    return 0;
}

int iRenderChar(psRender psRender, const char chr)
{
    const unsigned char *lookup = psRender->sFontUsed->get(chr);

    if (lookup)
    {
        const sRgb *color = NULL;

        for (unsigned int line = 0; line < psRender->sFontUsed->usHeight; line++)
        {
            for (unsigned int coln = 0; coln < psRender->sFontUsed->usWidth; coln++)
            {
                color = (lookup[line] << coln) & 0x80 ? psRender->sRgbFrntColor : psRender->sRgbBackColor;

                iRenderEditNextPixel(psRender, color);
            }
        }
        return 0;
    }
    return -1;
}

int iRenderString(psRender psRender, struct sString *psString)
{
    for (unsigned int ii = 0; ii < uiStringLen(psString); ii++)
    {
        const unsigned char *lookup = psRender->sFontUsed->get(sStringData(psString)[ii]);

        if (lookup)
        {
            const sRgb *color = NULL;

            for (unsigned int line = 0;
                 line < psRender->sFontUsed->usHeight;
                 line++)
            {
                for (unsigned int coln = 0;
                     coln < psRender->sFontUsed->usWidth;
                     coln++)
                {
                    color = (lookup[line] << coln) & 0x80 ? psRender->sRgbFrntColor : psRender->sRgbBackColor;

                    unsigned int uiCharOff = ii * psRender->sFontUsed->usWidth + coln;
                    unsigned int uiLineOff = line * sAreaWidth(&psRender->sArea);

                    iRenderEditPixelAt(psRender, color, (uiCharOff + uiLineOff) * psRender->psRgbFrm->uiBppx);
                }
            }
        }
    }
    return 0;
}

int iRenderAcquirePixBuff(psRender psRender, struct sBuf **pvBuff)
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

int iRenderSetFColor(psRender psRender, const sRgb *psRgb)
{
    if (!psRgb)
        return -1;

    psRender->sRgbFrntColor = psRgb;
    return 0;
}

int iRenderSetBColor(psRender psRender, const sRgb *psRgb)
{
    if (!psRgb)
        return -1;

    psRender->sRgbBackColor = psRgb;
    return 0;
}

int iRenderSetArea(psRender psRender, const sArea *psArea)
{
    psRender->sArea = *psArea;
    return 0;
}

psRender psRenderNew(const sArea *sAreaDisp,
                     psRgbFrm psRgbFrm,
                     unsigned int uiMaxBufSize)
{
    psRender ret = malloc(sizeof(struct sRender));
    memset(ret, 0, sizeof(struct sRender));

    unsigned int size;
    unsigned int buffIncInBytes = (sAreaDisp->end.sX * psRgbFrm->uiBppx);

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

    for (unsigned int ii = 0; ii < ret->ucBufCnt; ii++)
    {
        iRingBufPushFront(ret->psRingBuf,
                          (void *)sPixelBufferNew(size));
    }

    ret->sRgbFrntColor = &wte;
    ret->sRgbBackColor = &blk;

    return ret;
}