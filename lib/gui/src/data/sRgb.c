#include <gPort.h>
#include <sRgb.h>
#include <stddef.h>
#include <stdint.h>

int rgbColorShift(sRgb *const value, sRgb *const offSet)
{
    int ret = 0;
    if ((value->blu + offSet->blu >= 255) ||
        (value->red + offSet->red >= 255) ||
        (value->grn + offSet->grn >= 255))
    {
        ret = -1;
    }

    value->blu += offSet->blu;
    value->red += offSet->red;
    value->grn += offSet->grn;

    return ret;
}

void rgbColorFlash(sRgb *const value, sRgb *const offSet)
{
    value->blu = offSet->blu * 255;
    value->red = offSet->red * 255;
    value->grn = offSet->grn * 255;
}

const sRgb blk = {.red = 0x00, .grn = 0x00, .blu = 0x00};
const sRgb blu = {.red = 0x00, .grn = 0x00, .blu = 0xff};
const sRgb grn = {.red = 0x00, .grn = 0xff, .blu = 0x00};
const sRgb wte = {.red = 0xff, .grn = 0xff, .blu = 0xff};
const sRgb yel = {.red = 0xff, .grn = 0xff, .blu = 0x00};
const sRgb red = {.red = 0xff, .grn = 0x00, .blu = 0x00};
const sRgb cya = {.red = 0x00, .grn = 0xff, .blu = 0xff};

#define BIT_MASK(high) ((1U << (high)) - 1)

static unsigned int uiEncode18bits(cpsRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned int uiByteOff = uiPixOff *= 3;

    pcBuf[uiByteOff] = (color->red & BIT_MASK(6U)) << 2;
    pcBuf[uiByteOff + 1] = (color->grn & BIT_MASK(6U)) << 2;
    pcBuf[uiByteOff + 2] = (color->blu & BIT_MASK(6U)) << 2;
    return 3U;
}

static unsigned int uiDecode18bits(psRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned int uiByteOff = uiPixOff *= 3;

    color->red = pcBuf[uiByteOff] >> 2;
    color->grn = pcBuf[uiByteOff + 1] >> 2;
    color->blu = pcBuf[uiByteOff + 2] >> 2;
    return 3U;
}

static unsigned int uiEncode16bits(cpsRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned int uiByteOff = uiPixOff *= 2;

    unsigned char red = (color->red >> 3) & BIT_MASK(5U);
    unsigned char grn = (color->grn >> 2) & BIT_MASK(6U);
    unsigned char blu = (color->blu >> 3) & BIT_MASK(5U);

    pcBuf[uiByteOff] = (red << 3) | ((grn >> 3) & BIT_MASK(3U));
    pcBuf[uiByteOff + 1] = (grn << 5) | blu;
    return 2U;
}

static unsigned int uiDecode16bits(psRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned int uiByteOff = uiPixOff *= 2;

    color->red = (pcBuf[uiByteOff] >> 3) & BIT_MASK(4U);

    color->grn = ((pcBuf[uiByteOff] & BIT_MASK(3U)) << 3) |
                 ((pcBuf[uiByteOff + 1] & 0xe0) >> 5);

    color->blu = pcBuf[uiByteOff + 1] & BIT_MASK(4U);

    return 2U;
}

static unsigned int uiEncode12bits(cpsRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned char red = (color->red >> 4) & BIT_MASK(4);
    unsigned char grn = (color->grn >> 4) & BIT_MASK(4);
    unsigned char blu = (color->blu >> 4) & BIT_MASK(4);

    unsigned int uiByteOff = (12 * uiPixOff) >> 3;

    if (uiPixOff & 1U)
    {
        pcBuf[uiByteOff] &= BIT_MASK(4) << 4;
        pcBuf[uiByteOff] |= red;

        pcBuf[uiByteOff + 1] = (grn << 4) | blu;
        return 2U;
    }
    else
    {
        /** you are cheaters.  */
        pcBuf[uiByteOff] &= BIT_MASK(4);
        pcBuf[uiByteOff] = (red << 4) | grn;

        pcBuf[uiByteOff + 1] |= (blu << 4);
        return 1U;
    }
}

static unsigned int uiDecode12bits(psRgb color,
                                   unsigned char *pcBuf,
                                   unsigned int uiPixOff)
{
    unsigned int uiByteOff = (12 * uiPixOff) >> 3;

    color->red = (pcBuf[uiByteOff] >> 4) & BIT_MASK(4);
    color->grn = pcBuf[uiByteOff] & BIT_MASK(4);
    color->blu = (pcBuf[uiByteOff + 1] >> 4) & BIT_MASK(4);
    
    return 1U;
}

unsigned int pixelBitCount(eGuiEnum fmt)
{
    switch (fmt)
    {
    case eRGB_12_BITS_444:
        return 12;
    case eRGB_16_BITS_565:
        return 16;
    case eRGB_18_BITS_666:
        return 24;
    default:
        return 0U;
    }
}

unsigned int fullScreenByteCount(const short cols,
                                 const short rows,
                                 eGuiEnum fmt)
{
    switch (fmt)
    {
    case eRGB_12_BITS_444:
    {
        return (cols * rows * 3) >> 1;
    }
    case eRGB_16_BITS_565:
    {
        return (cols * rows * 2);
    }
    case eRGB_18_BITS_666:
    {
        return (cols * rows * 3);
    }
    default:
    {
        assert(0);
        return 0U;
    }
    }
}

static const sRgbFrm rgb_18bits_formatter = {.format = eRGB_18_BITS_666, .encode = uiEncode18bits, .decode = uiDecode18bits};
static const sRgbFrm rgb_16bits_formatter = {.format = eRGB_16_BITS_565, .encode = uiEncode16bits, .decode = uiDecode16bits};
static const sRgbFrm rgb_12bits_formatter = {.format = eRGB_12_BITS_444, .encode = uiEncode12bits, .decode = uiDecode12bits};

psRgbFrm rgb_18bits_formatter_h = &rgb_18bits_formatter;
psRgbFrm rgb_16bits_formatter_h = &rgb_16bits_formatter;
psRgbFrm rgb_12bits_formatter_h = &rgb_12bits_formatter;