#define MAX_ITEMS (8U)

#include <sGui.h>

#include <gPort.h>
#include <sLcd.h>
#include <sTerm.h>

#include <gutil.h>
#include <stdio.h>
#include <string.h>

char pcGuiMessageBuffer[128] = "";

typedef struct sGui
{
    sLcd lcd;
    sArea activeArea;

    void *items[MAX_ITEMS];
    unsigned short top;

    const sRgb *fColor;
    const sRgb *bColor;

} sGui;

static sGui gui;

typedef int (*pfiItemGraph)(void *);

int iGuiClearScreen(void);
void vTerminalFree(psTerm psTbx);
sArea sAreaGetFromItem(psTerm term);

static pfiItemGraph apfiItemDraw[eGUI_ITEM_LAST] = {NULL,
                                                    NULL,
                                                    iTermDraw};

static pfiItemGraph apfiItemWipe[eGUI_ITEM_LAST] = {NULL,
                                                    NULL,
                                                    iTermWipe};

static eGuiEnum eGuiGetItemType(void *item)
{
    assert(eGUI_ITEM_FIRST <= *(eGuiEnum *)item);
    assert(eGUI_ITEM_LAST > *(eGuiEnum *)item);
    return *(eGuiEnum *)item;
}

psTerm psTermGetActive(void)
{
    for (unsigned int ii = gui.top;
         ii >= 0;
         ii--)
    {
        if (eGUI_ITEM_TERM == eGuiGetItemType(gui.items[ii]))
        {
            return (psTerm)gui.items[ii];
        }
        /* code */
    }

    return NULL;
}

static psTerm psTermPush(sArea *area)
{
    for (unsigned int ii = 0; ii < MAX_ITEMS; ii++)
    {
        if (!gui.items[ii])
        {
            gui.items[ii] = (void *)psTermNew(area);
            gui.top = ii;
            return gui.items[ii];
        }
    }
    return NULL;
}

static void vItemPop(psTerm term)
{
    for (unsigned int ii = 0; ii < MAX_ITEMS; ii++)
    {
        if (ii != gui.top)
            if (term == gui.items[ii])
            {
                {
                    gui.items[ii] = gui.items[gui.top];
                    gui.items[gui.top] = NULL;
                }
                vTerminalFree(term);
                gui.top--;
                break;
            }
    }
}

static void vGuiItemForeach(int (*func)(void *))
{
    for (unsigned int ii = 0; ii < MAX_ITEMS; ii++)
    {
        if (gui.items[ii])
        {
            func(gui.items[ii]);
        }
        else
        {
            break;
        }
    }
}

int iGuiSwitchTerminal(psTerm term)
{
    if (psTermGetActive() != term)
    {
        for (unsigned int ii = 0; ii <= gui.top; ii++)
        {
            if (gui.items[ii] == term)
            {
                gui.items[ii] = gui.items[gui.top];
                gui.items[gui.top] = term;
                assert(psTermGetActive() == term);
                iTermDraw(term);
                return 0;
            }
        }
    }
    return -1;
}

int iGuiPrintf(const char *const str)
{
    psTerm term = psTermGetActive();
    if (term)
    {
        return iTerminalPrintf(term, str);
    }
    return -1;
}

int iGuiItemMove(void *pvItm, short sMvX, short sMvY)
{
    sGuiItem *item = (sGuiItem *)pvItm;
    sArea *psArea = &item->area;

    iAreaMove(psArea, sMvX, sMvY);
    item->pos = sPointNew(psArea->start.x, psArea->start.y);
    return 0;
}

int iGuiItemResize(void *pvItm, sPoint size)
{
    sGuiItem *item = (sGuiItem *)pvItm;
    sArea *sAreaItm = &item->area;

    assert(!iAreaResize(sAreaItm, size));
    assert(!iAreaResize(sAreaItm, size));

    item->pos.x = sAreaItm->start.x;
    item->pos.y = sAreaItm->start.y;
    return 0;
}

int iGuiItemsSplit(void)
{
    if (gui.top > 0)
    {
        unsigned int spaceing = sAreaLcdGetActiveArea(&gui.lcd).end.x / (gui.top + 1);

        for (unsigned int ii = 0; ii <= gui.top; ii++)
        {
            sArea termArea = sAreaGetFromItem(gui.items[ii]);

            iGuiItemResize(gui.items[ii],
                           sPointNew(termArea.end.x / (short)(gui.top + 1),
                                     termArea.end.y));
            iGuiItemMove(gui.items[ii], ii * spaceing, 0);
        }
    }

    iGuiClearScreen();
    vGuiItemForeach(iTermDraw);

    return 0;
}

void *iGuiTermOpen(void)
{
    psTerm term = NULL;

    sArea termArea = sAreaLcdGetFull(&gui.lcd);

    term = (psTerm)psTermPush(&termArea);

    if (term)
    {
        if (gui.top > 0)
        {
            iGuiItemsSplit();
        }
        else
        {
            iTermDraw(term);
        }
    }
    return (void *)term;
}

int vGuiItemDraw(void *item)
{
    return apfiItemDraw[(*(eGuiEnum *)item)](item);
}

int vGuiItemWipe(void *item)
{
    apfiItemWipe[(*(eGuiEnum *)item)](item);
    vItemPop(item);
    vGuiItemForeach(vGuiItemDraw);

    return 0;
}

int iGuiInit(void *driver,
             pfLcdDrvInit init,
             psRgbFrm formatter,
             cpsRgb bColor,
             cpsRgb fColor,
             const unsigned int maxBufSize)
{
    if (!driver ||
        !init ||
        !bColor ||
        !fColor ||
        !formatter ||
        !maxBufSize)
    {
        return -1;
    }

    memset(&gui, 0, sizeof(sGui));
    memset(&gui.lcd, 0, sizeof(struct sLcd));
    memset(&gui.items, 0, MAX_ITEMS * sizeof(void *));

    gui.lcd.driver = driver;
    gui.fColor = fColor;
    gui.bColor = bColor;
    gui.top = 0U;

    iInitLcdDriver(&gui.lcd,
                   init,
                   formatter,
                   maxBufSize);

    iLcdResetArea(&gui.lcd);

    gui.activeArea = sAreaLcdGetFull(&gui.lcd);

    iGuiFill(&blk);
    return 0;
}

int iGuiFill(cpsRgb fColor)
{
    assert(fColor);
    sArea area = sAreaLcdGetFull(&gui.lcd);
    assert(!iGuiFillArea(&area, fColor));
    return 0;
}

int iGuiFillArea(const sArea *area, cpsRgb fColor)
{
    assert(area);
    assert(fColor);

    runtime_init();
    runtime_start();

#if (GUI_TRANSMIT_ASYNC == GUI_TRANSMIT_MODE)
    ulTaskNotifyTake(pdTRUE, 0);
#endif

    iLcdSetArea(&gui.lcd, area);

    iLcdSetRamMode(&gui.lcd, eLCD_RAMW_MODE_STRT);
    void *buffer = pvLcdGetPixBuff(&gui.lcd);

    iLcdResetPayload(&gui.lcd, buffer);

    for (unsigned int line = 0; line < gui.lcd.pixBuffsDim.y; line++)
    {
        for (unsigned int coln = 0; coln < gui.lcd.pixBuffsDim.x; coln++)
        {
            iPixBufEdit(&gui.lcd,
                        buffer,
                        fColor,
                        sPointNew(coln, line));
        }
    }

    iPixBufSetMode(&gui.lcd, eBUFFER_MODE_CONT);

    iLcdMaxPayload(&gui.lcd, buffer);
    iLcdUpload(&gui.lcd, buffer);
    iLcdSetRamMode(&gui.lcd, eLCD_RAMW_MODE_CONT);

    while (uiRemainingBytes(&gui.lcd))
    {
        iLcdUpload(&gui.lcd, buffer);
    }

    runtime_stop();
    runtime_eval();
    return 0;
}

int iGuiDrawChar(const sArea *frm,
                 const char chr,
                 const font_h font,
                 cpsRgb fColor,
                 cpsRgb bColor)
{
    int ret = 0;

    const unsigned char *lookup = font->get(chr);

    assert(lookup);
    assert(!iLcdSetArea(&gui.lcd, frm));

    assert(!iPixBufSetMode(&gui.lcd, eBUFFER_MODE_ALTR));
    assert(!iLcdSetRamMode(&gui.lcd, eLCD_RAMW_MODE_STRT));

    const sRgb *color = NULL;

    void *buffer = pvLcdGetPixBuff(&gui.lcd);
    unsigned int payload = fullScreenByteCount(font->Width,
                                               font->Height,
                                               gui.lcd.formatter->format);

    iLcdResetPayload(&gui.lcd, buffer);

    for (unsigned int line = 0; line < font->Height; line++)
    {
        for (unsigned int coln = 0; coln < font->Width; coln++)
        {
            color = (lookup[line] << coln) & 0x80 ? fColor : bColor;
            iPixBufEdit(&gui.lcd,
                        buffer,
                        color,
                        sPointNew(coln, line));
        }
    }
    iLcdAddPayload(&gui.lcd, buffer, payload);
    assert(!iLcdUpload(&gui.lcd, buffer));

    return ret;
}

int iGuiDrawString(const sArea *frm,
                   const char *str,
                   const font_h font,
                   cpsRgb fColor,
                   cpsRgb bColor)
{
    int ret = 0;
    return ret;
}

int iGuiDrawRectangle(const sArea *area,
                      const sRgb *fColor,
                      const sRgb *bColor,
                      unsigned int thickness)
{
    sArea line = *area;

    if (bColor)
    {
        assert(!iGuiFillArea(&line, bColor)); /* filling */
    }

    iPointSetY(&line.end, area->start.y + thickness);
    assert(!iGuiFillArea(&line, fColor)); /* top line */

    iPointSetY(&line.start, area->end.y - thickness);
    iPointSetY(&line.end, area->end.y);
    assert(!iGuiFillArea(&line, fColor)); /* bottom line */

    line = *area;
    iPointSetX(&line.end, area->start.x + thickness);
    assert(!iGuiFillArea(&line, fColor)); /* left line */

    iPointSetX(&line.start, area->end.x - thickness);
    iPointSetX(&line.end, area->end.x);
    assert(!iGuiFillArea(&line, fColor)); /* right line */

    return 0;
}

int iGuiClearScreen(void)
{
    assert(!iGuiFill(gui.bColor));
    return 0;
}

unsigned int uiGuiMaxStringLen(void)
{
    return uiStringMaxLen();
}

int iGuiDrawImge(void *item)
{
    (void)item;
    return 0;
}

int iGuiDrawClck(void *item)
{
    (void)item;
    return 0;
}

/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */

void assert_failed(uint8_t *file, uint32_t line)
{
    while (1)
    {
    }
}

void guiAssert(int expr, char *file, unsigned int line)
{
    /*     iGuiClearScreen();
        sprintf(pcGuiMessageBuffer, "assert failed %s:%.3lu", file, line);
        iGuiPrintf(pcGuiMessageBuffer); */
    if (!expr)
    {
        assert_failed((uint8_t *)file, line);
    }
}