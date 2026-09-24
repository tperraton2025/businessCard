#ifndef RGB_FORMATS_H
#define RGB_FORMATS_H

#include <enum.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    char red;
    char grn;
    char blu;
} sRgb;

typedef sRgb *psRgb;
typedef const sRgb *const cpsRgb;

int rgbColorShift(sRgb *const, sRgb *const);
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
    unsigned int (*encode)(cpsRgb,
                           unsigned char *,
                           unsigned int off);
    unsigned int (*decode)(psRgb,
                           unsigned char *,
                           unsigned int off);
} sRgbFrm;

typedef const sRgbFrm *psRgbFrm;

extern psRgbFrm rgb_18bits_formatter_h;
extern psRgbFrm rgb_16bits_formatter_h;
extern psRgbFrm rgb_12bits_formatter_h;

unsigned int fullScreenByteCount(const short cols,
                                 const short rows,
                                 eGuiEnum fmt);
unsigned int pixelBitCount(eGuiEnum fmt);
unsigned int pixelByteOffset(eGuiEnum fmt);

#endif // RGB_FORMATS_H