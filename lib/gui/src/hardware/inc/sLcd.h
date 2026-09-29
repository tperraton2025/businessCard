#ifndef S_LCD_H
#define S_LCD_H

#include <sArea.h>
#include <sBuf.h>
#include <sGui.h>
#include <sLcdm.h>
#include <stddef.h> 


typedef struct sLcd *psLcd;
typedef int32_t (*drvInit)(void *, void *);

/** Lcd management */
psLcd psLcdNew(drvInit init, void *driver, psRgbFrm frmt);

int32_t iLcdScroll(psLcd, short);
int32_t iLcdSetArea(psLcd, const sArea *const);
int32_t iLcdResetArea(psLcd);

int32_t iLcdGetArea(psLcd, sArea *);
int32_t iLcdGetFullArea(psLcd, sArea *);

uint32_t uiRemainingBytes(psLcd);

int32_t iLcdUpload(psLcd, psBuf, const eGuiEnum);

#endif