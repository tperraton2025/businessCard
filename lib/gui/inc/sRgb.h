#ifndef RGB_FORMATS_H
#define RGB_FORMATS_H

#include <enum.h>
#include <stddef.h> 

typedef struct
{
   int8_t red;
   int8_t grn;
   int8_t blu;
} sRgb;

typedef sRgb *psRgb;
typedef const sRgb *const cpsRgb;

int32_t rgbColorShift(sRgb *const, sRgb *const);
void rgbColorFlash(sRgb *const, sRgb *const);

extern const sRgb blk;
extern const sRgb blu;
extern const sRgb grn;
extern const sRgb wte;
extern const sRgb yel;
extern const sRgb red;
extern const sRgb cya;

typedef struct
{
    eGuiEnum format;
    uint32_t (*encode)(cpsRgb,
                           uint8_t *,
                           uint32_t off);
    uint32_t (*decode)(psRgb,
                           uint8_t *,
                           uint32_t off);
    uint32_t uiBppx;
} sRgbFrm;

typedef const sRgbFrm *psRgbFrm;

extern psRgbFrm rgb_18bits_formatter_h;
extern psRgbFrm rgb_16bits_formatter_h;
extern psRgbFrm rgb_12bits_formatter_h;

uint32_t uiAreaSizeInBytes(const short cols,
                               const short rows,
                               eGuiEnum fmt); 

#endif // RGB_FORMATS_H