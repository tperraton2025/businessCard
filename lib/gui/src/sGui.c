#define MAX_ITEMS (8U)
#include <core_assert.h>

#include <sGui.h>

#include <gPort.h>
#include <sClock.h>
#include <sItem.h>
#include <sString.h>
#include <sTerm.h>
#include <stdint.h>

#include <core_util.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

char pcGuiMessageBuffer[128] = "";

typedef struct sGui
{
    sItem sItem;

    void *items[MAX_ITEMS];
    uint16_t top;

    const sRgb *sRgbF;
    const sRgb *sRgbB;

} sGui;

static sGui gui;

typedef int32_t (*pfiItemFunc)(void *);

void vTerminalFree(psTerm psTbx);
int32_t vGuiItemDraw(void *item);

static pfiItemFunc apfiItemDraw[eGUI_ITEM_LAST] = {iTerminalDraw,
                                                   NULL,
                                                   NULL,
                                                   NULL,
                                                   iClockDraw};

static pfiItemFunc apfiItemWipe[eGUI_ITEM_LAST] = {NULL,
                                                   NULL,
                                                   NULL};

eGuiEnum eGuiEnumGet(void *pvItem)
{
    assert(eGUI_ITEM_FIRST <= *(eGuiEnum *)pvItem);
    assert(eGUI_ITEM_LAST > *(eGuiEnum *)pvItem);
    return *(eGuiEnum *)pvItem;
}

void *psItemGetFirst(eGuiEnum eGuiEnum)
{
    for (uint32_t ii = gui.top;
         ii >= 0U && ii <= gui.top;
         ii--)
    {
        if (eGuiEnum == eGuiEnumGet(gui.items[ii]))
        {
            return gui.items[ii];
        }
        /* code */
    }

    return NULL;
}

static psTerm psItemPush(void *pvItem)
{
    for (uint32_t ii = 0; ii < MAX_ITEMS; ii++)
    {
        if (!gui.items[ii])
        {
            gui.items[ii] = pvItem;
            gui.top = ii;
            return gui.items[ii];
        }
    }
    return NULL;
}

static void vItemPop(psTerm term)
{
    for (uint32_t ii = 0; ii < MAX_ITEMS; ii++)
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

static void vGuiItemForeach(int32_t (*func)(void *))
{
    for (uint32_t ii = 0; ii < MAX_ITEMS; ii++)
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

int32_t iGuiSwitchItem(void *pvItem)
{
    if (gui.items[gui.top] != pvItem)
    {
        for (uint32_t ii = 0; ii <= gui.top; ii++)
        {
            if (gui.items[ii] == pvItem)
            {
                gui.items[ii] = gui.items[gui.top];
                gui.items[gui.top] = pvItem;

                vGuiItemForeach(vGuiItemDraw);
                return 0;
            }
        }
    }
    return -1;
}

int32_t iGuiPrintf(const char *const str)
{
    psTerm term = psItemGetFirst(eGUI_ITEM_TERM);
    if (term)
    {
        return iTerminalPrintf(term, str);
    }
    return -1;
}

void *iGuiTermOpen(void)
{
    psTerm term = NULL;

    iLcdGetFullArea(gui.sItem.psLcd, &gui.sItem.sArea);

    term = (psTerm)psItemPush(psTermNew(&gui.sItem));

    if (term)
    {
        if (gui.top > 0)
        {
            iItemsSplit();
        }
        else
        {
            iTerminalDraw(term);
        }
    }
    return (void *)term;
}

int32_t vGuiItemDraw(void *item)
{
    if (apfiItemDraw[((*(eGuiEnum *)item))])
    {
        return apfiItemDraw[(*(eGuiEnum *)item)](item);
    }
    return -1;
}

int32_t vGuiItemWipe(void *item)
{
    apfiItemWipe[(*(eGuiEnum *)item)](item);
    vItemPop(item);
    vGuiItemForeach(vGuiItemDraw);

    return 0;
}

int32_t iItemsSplit(void)
{
    if (gui.top > 0)
    {
        sArea dispArea;
        iLcdGetFullArea(gui.sItem.psLcd, &dispArea);

        uint32_t spaceing = dispArea.end.sX / (gui.top + 1);

        for (uint32_t ii = 0; ii <= gui.top; ii++)
        {
            iItemResize(gui.items[ii],
                        sPointNew(sAreaWidth(&dispArea) / (short)(gui.top + 1),
                                  dispArea.end.sY));
            iItemMove(gui.items[ii], ii * spaceing, 0);
        }
    }

    iGuiClearScreen();
    vGuiItemForeach(vGuiItemDraw);

    return 0;
}

int32_t iGuiInit(void *driver,
                 pfLcdDrvInit init,
                 psRgbFrm formatter,
                 cpsRgb bColor,
                 cpsRgb fColor,
                 const uint32_t maxBufSize)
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
    memset(&gui.items, 0, MAX_ITEMS * sizeof(void *));

    gui.sItem.psLcd = psLcdNew(init, driver, formatter);
    gui.sItem.psGui = &gui;

    gui.sRgbF = fColor;
    gui.sRgbB = bColor;
    gui.top = 0U;

    iLcdResetArea(gui.sItem.psLcd);

    sArea sAreaFullDisp;
    iLcdGetFullArea(gui.sItem.psLcd, &sAreaFullDisp);

    iItemSetWindow(&gui.sItem, &sAreaFullDisp);

    gui.sItem.psRender = psRenderNew(&sAreaFullDisp, formatter, maxBufSize);

    iGuiClearScreen();

    // psItemPush(psClkNew(&gui.sItem));

    return 0;
}

int32_t iGuiFill(cpsRgb cpsRgb)
{
    assert(cpsRgb);
    return 0;
}

int32_t iGuiClearScreen(void)
{
    sArea sAreaFullDisp;
    iLcdGetFullArea(gui.sItem.psLcd, &sAreaFullDisp);
    assert(!iItemFillArea(&gui.sItem, &sAreaFullDisp, gui.sRgbB));
    return 0;
}

int32_t iItemDrawImge(void *item)
{
    (void)item;
    return 0;
}

int32_t iItemDrawClck(void *item)
{
    (void)item;
    return 0;
}

int32_t iGuiTick(void)
{
    psClk clock = (psClk)psItemGetFirst(eGUI_ITEM_CLCK);
    if (clock)
    {
        iClockTick(clock);
    }
    return -1;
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

void guiAssert(int32_t expr, char *file, uint32_t line)
{
    /*
    iGuiClearScreen();
    sprintf(pcGuiMessageBuffer, "assert failed %s:%.3u", file, line);
    iGuiPrintf(pcGuiMessageBuffer);
    */

    if (!expr)
    {
        assert_failed((uint8_t *)file, line);
    }
}