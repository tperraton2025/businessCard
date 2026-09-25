#ifndef S_LCD_H
#define S_LCD_H

#include <sArea.h>
#include <sBuf.h>
#include <sGui.h>
#include <sLcdm.h>
#include <sRgb.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    struct sBuf *buf;
    unsigned int payload;
    eGuiEnum status;
} sPixBuf;

typedef struct sLcd
{
    void *driver;

    struct sLcdm funcs;
    struct
    {
        sArea area;
        unsigned int bytesTotl;
        unsigned int bytesDone;
    } refresh;

    psRgbFrm psRgbFrm;

    unsigned char ucCurBuf;
    unsigned char ucBufCnt;
    eGuiEnum ucBufUse;

    psRingBuf pixBuffs;
    sPoint pixBuffsDim;
    sPixBuf *psPixBufCur;

} sLcd;

typedef struct sLcd *psLcd;

/** Lcd management */
int iLcdInit(void *,
                   drvInit,
                   psRgbFrm,
                   const unsigned int);

int iLcdScroll(void *, short);
int iLcdSetArea(void *, const sArea *const);
int iLcdResetArea(void *);
unsigned int uiRemainingBytes(void *pslcd);
sArea sAreaLcdGetFull(void *);
sArea sAreaLcdGetActiveArea(void *);

/** Pixel buffers */
int iLcdGetPixBuff(psLcd);
int iLcdEditPixel(psLcd, cpsRgb);
int iLcdUpload(psLcd pslcd , const eGuiEnum);  
int iLcdFillBuffer(psLcd pslcd, const sRgb *);

sPixBuf *sPixBufNew(unsigned int);

#endif