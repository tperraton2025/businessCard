

#include <fonts.h>
#include <gPort.h>
#include <sBuf.h>
#include <sLcd.h>
#include <sRgb.h>

#include <core_assert.h>
#include <core_util.h>

#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct sLcd
{
    void *driver;

    struct sLcdm funcs;
    struct
    {
        sArea area;
        uint32_t bytesTotl;
        uint32_t bytesDone;
    } refresh;

    psRgbFrm psRgbFrm;

} sLcd;

typedef int32_t (*drvInit)(void *, void *);

int32_t iLcdUpload(psLcd psLcd, psBuf psBuf, eGuiEnum mode)
{
    if ((!psLcd) ||
        (mode < eLCD_RAMW_MODE_FIRST) ||
        (mode >= eLCD_RAMW_MODE_LAST))
    {
        return -1;
    }


    uint8_t *pucData = pucBufData(psBuf);
    uint32_t *uiLoad = uiBufLoad(psBuf);

    drvUpload upload = eLCD_RAMW_MODE_STRT == mode
                           ? psLcd->funcs.upload
                           : psLcd->funcs.uploadCont;

    *uiLoad = MIN(uiRemainingBytes(psLcd), *uiLoad);
    psLcd->refresh.bytesDone += *uiLoad;

    assert(*uiLoad);
    assert(pucData);
    assert(!upload(psLcd->driver, pucData, *uiLoad));
    return 0;
}

psLcd psLcdNew(drvInit init, void *driver, psRgbFrm frmt)
{
    psLcd psLcd = malloc(sizeof(struct sLcd));

    psLcd->driver = driver;
    psLcd->psRgbFrm = frmt;

    assert(!init(psLcd->driver, &psLcd->funcs));

    for (void *ii = &psLcd->funcs;
         ii < ((void *)&psLcd->funcs) + (sizeof(struct sLcdm) / sizeof(void *));
         ii++)
    {
        assert(ii);
    }

    psLcd->refresh.area = psLcd->funcs.getAreaFull(psLcd->driver);

    return psLcd;
}

int32_t iLcdScroll(psLcd psLcd, short scroll)
{
    return psLcd->funcs.scroll(psLcd->driver, scroll);
}

int32_t iLcdSetArea(psLcd pslcd, const sArea *const area)
{

    if ((area->start.sX > area->end.sX) ||
        (area->start.sY > area->end.sY))
    {
        return -1;
    }
    pslcd->refresh.area = *area;
    pslcd->refresh.bytesDone = 0;
    pslcd->refresh.bytesTotl = uiAreaSizeInBytes(sAreaHeight(area),
                                                 sAreaWidth(area),
                                                 pslcd->psRgbFrm->format);
    return pslcd->funcs.setArea(pslcd->driver, area);
}

uint32_t uiRemainingBytes(psLcd pslcd)
{

    assert(pslcd->refresh.bytesTotl >= pslcd->refresh.bytesDone);
    return pslcd->refresh.bytesTotl - pslcd->refresh.bytesDone;
}

int32_t iLcdResetArea(psLcd pslcd)
{
    sArea area = pslcd->funcs.getAreaFull(pslcd->driver);
    iLcdSetArea(pslcd, &area);
    return 0;
}

int32_t iLcdGetFullArea(psLcd pslcd, sArea *ppsArea)
{
    *ppsArea = pslcd->funcs.getAreaFull(pslcd->driver);
    return 0;
}

int32_t iLcdGetArea(psLcd pslcd, sArea *ppsArea)
{
    *ppsArea = pslcd->funcs.getArea(pslcd->driver);
    return 0;
}
