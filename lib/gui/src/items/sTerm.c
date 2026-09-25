#include <gPort.h>
#include <runtime.h>
#include <sArea.h>
#include <sEditor.h>
#include <sGui.h>
#include <sRgb.h>
#include <sTerm.h>

#include <sBuf.h>
#include <sPoint.h>
#include <sString.h>
#include <stdio.h>
#include <string.h>

#include <ansi.h>
#include <fonts.h>
#include <gutil.h>

typedef struct sWindow
{
    short sBorderThickness;
    sArea focus; /*text area to print*/
} sWindow;

typedef struct sTerm
{
    sGuiItem item;
    sWindow window;
    sTxtEd editor;

    psRingBuf strings;
} sTerm;

typedef struct sAnsiColor
{
    const char *str;
    const sRgb *color;
} sAnsiColor;

static sAnsiColor ansiColors[] = {{.color = &blk, .str = ANSI_TMOD_BLACK},
                                  {.color = &wte, .str = ANSI_TMOD_WHITE},
                                  {.color = &red, .str = ANSI_TMOD_RED},
                                  {.color = &blu, .str = ANSI_TMOD_BLUE},
                                  {.color = &grn, .str = ANSI_TMOD_GREEN},
                                  {.color = &yel, .str = ANSI_TMOD_YELLOW},
                                  {.color = &cya, .str = ANSI_TMOD_CYAN}};

psTerm psTermGetActive(void);

/** private GUI api */
int iGuiItemMove(void *, short, short);
int iGuiItemResize(void *, sPoint);

static unsigned int iParseChar(psTerm term, const char *chr);

static int iTerminalPrompt(psTerm term,
                           const struct sString *const psStr)
{
    int ret = 0;

    if (!psStr)
        return -1;

    unsigned short usCharOffset = 0U;

    unsigned int len = uiStringLen(psStr);

    for (; usCharOffset < len;)
    {
        usCharOffset += iParseChar(term, &sStringData(psStr)[usCharOffset]);
    }
    return ret;
}

/** private functions */

static int iTerminalResetCursor(psTerm term)
{
    term->editor.sPointCursor.sY = 1;
    term->editor.sPointCursor.sX = 1;

    return 0;
}

static int iTerminalWipeText(psTerm term)
{
    runtime_init();
    runtime_start();

    int ret = 0;

    sArea wipeArea = term->item.area;
    iAreaShrink(&wipeArea, term->window.sBorderThickness);

    ret = iGuiFillArea(&wipeArea, term->editor.sRgbBackColor); /* filling */
    iTerminalResetCursor(term);

    runtime_stop();
    runtime_eval();

    return ret;
}

static void vTerminalPomptLastLines(psTerm term)
{

    iTerminalResetCursor(term);

    unsigned int strcnt = iRingBufItemsCount(term->strings);
    unsigned int maxLns = term->window.focus.end.sY;
    unsigned int frstLine = (strcnt > maxLns ? strcnt - maxLns : 0);

    if (strcnt)
    {
        psString str = NULL;
        for (unsigned int ii = frstLine;
             ii < strcnt;
             ii++)
        {
            str = (psString)pvRingBufPeek(term->strings, ii);
            if (!str)
            {
                break;
            }
            iTerminalPrompt(term, str);
        }
    }
}

static int iTerminalSetStringAreaFromPos(psTerm term)
{
    int ret = 0;

    sArea *sAreaFocus = &term->window.focus;
    sPoint *cPointPos = &term->editor.sPointCursor;
    const sFont *sFontUsed = term->editor.sFontUsed;

    short sXStart = term->item.pos.sX;
    short sYStart = term->item.pos.sY;

    sXStart += (cPointPos->sX - sAreaFocus->start.sX) * sFontUsed->usWidth;
    sYStart += (cPointPos->sY - sAreaFocus->start.sY) * sFontUsed->usHeight;

    if ((sXStart < (short)0) ||
        (sYStart < (short)0))
    {
        ret = -1;
    }

    if (!ret)
    {
        ret = iAreaSet(&term->editor.sAreaChr,
                       sPointNew(sXStart,
                                 sYStart),
                       sPointNew(sFontUsed->usWidth,
                                 sFontUsed->usHeight));
    }
    return ret;
}

static int iTerminalInFocus(psTerm term)
{
    sPoint *cPos = &term->editor.sPointCursor;
    sArea *wFoc = &term->window.focus;

    return (cPos->sX <= wFoc->end.sX &&
            cPos->sX >= wFoc->start.sX &&
            cPos->sY >= wFoc->start.sY &&
            cPos->sY <= wFoc->end.sY);
}

static int iTerminalMoveCursor(psTerm term, short line, short coln)
{
    if ((line < (short)0) || (coln < (short)0))
    {
        return -1;
    }

    term->editor.sPointCursor.sY = line;
    term->editor.sPointCursor.sX = coln;

    return 0;
}

static unsigned int iTerminalParseAnsiTextMode(psTerm term, const char *chr)
{
    for (unsigned int ii = 0;
         ii < sizeof(ansiColors) / sizeof(ansiColors[0]);
         ii++)
    {
        unsigned int len = strlen(ansiColors[ii].str);
        if (!strncmp(ansiColors[ii].str, chr, len))
        {
            term->editor.sRgbTextColor = ansiColors[ii].color;
            return len;
        }
    }
    return 0;
}

static unsigned int iTerminalParseAnsi(psTerm term, const char *chr)
{
    unsigned int mode;
    unsigned int color;
    if (2 == sscanf(chr, ANSI_TMOD_FMT, &mode, &color))
    {
        return iTerminalParseAnsiTextMode(term, chr);
    }

    if (1 == sscanf(chr, ERASE_FMT, &mode))
    {
        iTerminalWipeText(term);
        void *string = NULL;

        do
        {
            string = pvRingBufPopFirst(term->strings);
            if (string)
            {
                sStringFree(string);
                string = pvRingBufPopFirst(term->strings);
            }
        } while (string);

        return (unsigned int)(strchr(chr, 'J') + 1 - chr);
    }

    return 1;
}

static unsigned int iParseChar(psTerm term, const char *chr)
{
    switch (*chr)
    {
    case '\n':
    {
        assert(!iTerminalMoveCursor(term, term->editor.sPointCursor.sY + 1, 1));
        return 1;
    }
    case '\r':
    {
        assert(!iTerminalMoveCursor(term, term->editor.sPointCursor.sY, 1));
        return 1;
    }
    case '\e':
    {
        return iTerminalParseAnsi(term, chr);
    }
    case '\t':
    {
        iTerminalPrompt(term, psTabStr);
        return 1;
    }
    default:
    { 
        if (iTerminalInFocus(term))
        {
            assert(!iTerminalSetStringAreaFromPos(term));
            assert(!iGuiDrawChar(&term->editor.sAreaChr,
                                 *chr,
                                 term->editor.sFontUsed,
                                 term->editor.sRgbTextColor,
                                 term->editor.sRgbBackColor));
        }
        iTerminalMoveCursor(term, term->editor.sPointCursor.sY, term->editor.sPointCursor.sX + 1);
        return 1;
    }
    }
}

void *psTermNew(const sArea *area)
{
    psTerm term = malloc(sizeof(sTerm));
    memset(term, 0, sizeof(sTerm));

    term->item.type = eGUI_ITEM_TERM;
    term->item.area = *area;

    term->editor.sRgbFrntColor = &wte;
    term->editor.sRgbTextColor = &wte;
    term->editor.sRgbBackColor = &blk;
    term->editor.sFontUsed = font8_h;
    term->editor.uiCharCnt = 1U;

    short sWidth = sAreaWidth(&term->item.area);
    short sHeight = sAreaHeight(&term->item.area);

    term->window.sBorderThickness = 1;
    term->window.focus.end.sX = (sWidth / term->editor.sFontUsed->usWidth) - 1;
    term->window.focus.end.sY = (sHeight / term->editor.sFontUsed->usHeight) - 1;

    iTerminalResetCursor(term);
    iTerminalSetStringAreaFromPos(term);

    term->strings = psRingBufNew(term->window.focus.end.sY);
    assert(term->strings);

    return (void *)term;
}

void freeTerminal(void *pvItm)
{
    psTerm term = (psTerm)pvItm;
    vRingBufFree(term->strings);
    free(term);
}

int iTerminalPrintf(void *pvItm, const char *const str)
{
    runtime_init();
    runtime_start();
    psTerm term = (psTerm)pvItm;
    assert(eGUI_ITEM_TERM == term->item.type);

    if (!iRingBufSpaceLeft(term->strings))
    {
        sStringFree(pvRingBufPopFirst(term->strings));
        iTerminalWipeText(term);
    }

    iRingBufPushFront(term->strings, psStringNew(str));

    vTerminalPomptLastLines(term);
    runtime_stop();
    runtime_eval();
    return 0;
}

int iTermDraw(void *pvItm)
{
    psTerm term = (psTerm)pvItm;
    assert(eGUI_ITEM_TERM == term->item.type);

    iGuiDrawRectangle(&term->item.area,
                      term->editor.sRgbFrntColor,
                      term->editor.sRgbBackColor,
                      term->window.sBorderThickness);

    short sWidth = sAreaWidth(&term->item.area);
    short sHeight = sAreaHeight(&term->item.area);

    term->window.focus.end.sX = (sWidth / term->editor.sFontUsed->usWidth) - 1;
    term->window.focus.end.sY = (sHeight / term->editor.sFontUsed->usHeight) - 1;

    vTerminalPomptLastLines(term);
    return 0;
}

int iTermWipe(void *pvItm)
{
    psTerm term = (psTerm)pvItm;
    assert(eGUI_ITEM_TERM == term->item.type);
    int ret = 0;
    ret = iGuiFillArea(&term->item.area, term->editor.sRgbTextColor); /* filling */
    return ret;
}

sArea sAreaGetFromItem(void *pvItm)
{
    return ((sGuiItem *)pvItm)->area;
}
