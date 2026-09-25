
#include <sEditor.h>

int iGuiEditChar(const sArea *frm,
                 const unsigned char *lookup,
                 const font_h font,
                 cpsRgb fColor,
                 cpsRgb bColor)
{
    int ret = 0;

    if (lookup)
    {
        const sRgb *color = NULL;

        for (unsigned int line = 0; line < font->usHeight; line++)
        {
            for (unsigned int coln = 0; coln < font->usWidth; coln++)
            {
                color = (lookup[line] << coln) & 0x80 ? fColor : bColor;
                iLcdEditPixel(&gui.lcd, color);
            }
        }
    }
    return ret;
}

int iGuiDrawChar(const sArea *frm,
                 const char chr,
                 const font_h font,
                 cpsRgb fColor,
                 cpsRgb bColor)
{
    int ret = 0;
    const unsigned char *lookup = font->get(chr);
    if (lookup)
    {
        iLcdGetPixBuff(&gui.lcd);

        assert(!iLcdSetArea(&gui.lcd, frm));

        iGuiEditChar(frm, lookup, font, fColor, bColor);

        assert(!iLcdUpload(&gui.lcd, eLCD_RAMW_MODE_STRT));
    }
    return ret;
}