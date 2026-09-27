#ifndef S_LCD_H
#define S_LCD_H

#include <sArea.h>
#include <sBuf.h>
#include <sGui.h>
#include <sLcdm.h>
#include <stddef.h> 


typedef struct sLcd *psLcd;
typedef int (*drvInit)(void *, void *);

/** Lcd management */
psLcd psLcdNew(drvInit init, void *driver, psRgbFrm frmt);

int iLcdScroll(psLcd, short);
int iLcdSetArea(psLcd, const sArea *const);
int iLcdResetArea(psLcd);

int iLcdGetArea(psLcd, sArea *);
int iLcdGetFullArea(psLcd, sArea *);

unsigned int uiRemainingBytes(psLcd);

int iLcdUpload(psLcd, psBuf, const eGuiEnum);

#endif