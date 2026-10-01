#ifndef S_LCD_METHODS_H
#define S_LCD_METHODS_H

#include <sArea.h>
#include <stdint.h>

typedef int32_t (*drvEnable)(void *);
typedef int32_t (*drvDisabl)(void *);
typedef int32_t (*drvDimmer)(void *, const uint8_t);
typedef int32_t (*drvRotate)(void *, const eGuiEnum);

typedef int32_t (*drvRstAra)(void *);
typedef int32_t (*drvVsmode)(void *, short);
typedef int32_t (*drvColMod)(void *, const eGuiEnum);

typedef int32_t (*drvSetAra)(void *, const sArea *const);
typedef int32_t (*drvRstAra)(void *);
typedef int32_t (*drvUpload)(void *, const uint8_t *const,
                             uint32_t bufSize);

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

typedef int32_t (*pfLcdDrvInit)(void *, void *);

#endif