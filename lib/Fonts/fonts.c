#include <fonts.h>
#include <core_util.h>

extern const sFont sFont24;
extern const sFont sFont20;
extern const sFont sFont16;
extern const sFont sFont12;
extern const sFont sFont8;

static unsigned char ucFontIndex = 0U;

static const psFont ppsFonts[] = {
    &sFont8,
    &sFont12,
    &sFont20,
    &sFont16,
    &sFont24};

const psFont psFontGetDefault(void)
{
    ucFontIndex = 0U;
    return ppsFonts[ucFontIndex];
}

const psFont psFontEnlarge(void)
{
    ucFontIndex = (ucFontIndex + 1U) % ARRAY_DIM(ppsFonts);
    return ppsFonts[ucFontIndex];
}

const psFont psFontShrink(void)
{
    ucFontIndex = ucFontIndex ? ucFontIndex - 1 : 0;
    return ppsFonts[ucFontIndex];
}