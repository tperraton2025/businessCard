#ifndef S_LCD_METHODS_H
#define S_LCD_METHODS_H

#include <sArea.h>


typedef int (*drvEnable)(void *);
typedef int (*drvDisabl)(void *);
typedef int (*drvDimmer)(void *, const unsigned char);
typedef int (*drvRotate)(void *, const eGuiEnum);

typedef int (*drvRstAra)(void *);
typedef int (*drvVsmode)(void *, short);
typedef int (*drvColMod)(const eGuiEnum);

typedef int (*drvSetAra)(void *, const sArea *const);
typedef int (*drvRstAra)(void *);
typedef int (*drvUpload)(const unsigned char *const,
                         unsigned int bufSize);

typedef sArea (*drvGetAra)(void *);

struct sLcdm
{
    drvEnable enable;
    drvDisabl disable;
    drvDimmer dimm;
    drvRotate rotate;
    drvVsmode scroll;
    drvColMod setFmt;

    drvSetAra setArea;
    drvGetAra getArea;
    drvGetAra getAreaFull;
    drvRstAra resetArea;
    
    drvUpload upload;
    drvUpload uploadCont;
};

typedef int (*pfLcdDrvInit)(void *, void *);

#endif