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

    psRgbFrm formatter;

    unsigned char ucCurBuf;
    unsigned char ucBufCnt;
    eGuiEnum ucBufUse;
    eGuiEnum ucRamWrM;

    psRingBuf pixBuffs;
    sPoint pixBuffsDim;

} sLcd;

typedef struct sLcd *psLcd;

/** Lcd management */
int iInitLcdDriver(void *,
                  drvInit,
                  psRgbFrm,
                  const unsigned int);

int iLcdScroll(void *, short);
int iLcdSetArea(void *, const sArea *const);
int iLcdResetArea(void *);
unsigned int uiRefreshedBytes(void *pslcd);
unsigned int uiRemainingBytes(void *pslcd);
int iLcdSetRamMode(void *pslcd, const eGuiEnum mode);

sArea sAreaLcdGetFull(void *);
sArea sAreaLcdGetActiveArea(void *);

/** Pixel buffers */
void *pvLcdGetPixBuff(void *);
int iPixBufEdit(void *,
                void *const,
                cpsRgb,
                const sPoint);
int iLcdUpload(void *, void *const);
int iPixBufSetMode(void *, const eGuiEnum);
int iLcdResetPayload(void *, void *const);
int iLcdAddPayload(void *, void *const, unsigned int);
int iLcdMaxPayload(void *pslcd, void *const psPixB);
sPixBuf *sPixBufNew(unsigned int);

int iPixBufFill(void *, void *const, cpsRgb);

#endif