#include <gPort.h>
#include <runtime.h>
#include <sArea.h>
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
    unsigned short usCharOffset = 0U;
    assert(psStr);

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
    term->editor.pos.y = 1;
    term->editor.pos.x = 1;

    return 0;
}

static int iTerminalWipeText(psTerm term)
{
    runtime_init();
    runtime_start();

    int ret = 0;

    sArea wipeArea = term->item.area;
    iAreaShrink(&wipeArea, term->window.sBorderThickness);

    ret = iGuiFillArea(&wipeArea, term->editor.bColor); /* filling */
    iTerminalResetCursor(term);

    runtime_stop();
    runtime_eval();

    return ret;
}

static void vTerminalPomptLastLines(psTerm term)
{

    iTerminalResetCursor(term);

    unsigned int strcnt = iRingBufItemsCount(term->strings);
    unsigned int maxLns = term->window.focus.end.y;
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

static int iTerminalSetAreaFromPos(psTerm term)
{
    sArea *sAreaFocus = &term->window.focus;
    sPoint *cPointPos = &term->editor.pos;
    const sFont *sFontUsed = term->editor.font;

    short xStart = term->item.pos.x;
    short yStart = term->item.pos.y;

    xStart += (cPointPos->x - sAreaFocus->start.x) * sFontUsed->Width;
    yStart += (cPointPos->y - sAreaFocus->start.y) * sFontUsed->Height;

    assert(xStart > (short)0);
    assert(yStart > (short)0);

    int ret = iAreaSet(&term->editor.area,
                       sPointNew(xStart,
                                 yStart),
                       sPointNew(sFontUsed->Width,
                                 sFontUsed->Height));
    assert(!ret);
    return ret;
}

static int iTerminalInFocus(psTerm term)
{
    sPoint *cPos = &term->editor.pos;
    sArea *wFoc = &term->window.focus;

    return (cPos->x <= wFoc->end.x &&
            cPos->x >= wFoc->start.x &&
            cPos->y >= wFoc->start.y &&
            cPos->y <= wFoc->end.y);
}

static int iTerminalMoveCursor(psTerm term, short line, short coln)
{
    assert(line > (short)0);
    assert(coln > (short)0);

    term->editor.pos.y = line;
    term->editor.pos.x = coln;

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
            term->editor.tColor = ansiColors[ii].color;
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
        iTerminalMoveCursor(term, term->editor.pos.y + 1, 1);
        return 1;
    }
    case '\r':
    {
        iTerminalMoveCursor(term, term->editor.pos.y, 1);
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
            assert(!iTerminalSetAreaFromPos(term));
            assert(!iGuiDrawChar(&term->editor.area,
                                 *chr,
                                 term->editor.font,
                                 term->editor.tColor,
                                 term->editor.bColor));
        }
        iTerminalMoveCursor(term, term->editor.pos.y, term->editor.pos.x + 1);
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

    term->editor.fColor = &wte;
    term->editor.tColor = &wte;
    term->editor.bColor = &blk;
    term->editor.font = font8_h;

    short sWidth = sAreaWidth(&term->item.area);
    short sHeight = sAreaHeight(&term->item.area);
    
    term->window.sBorderThickness = 1;
    term->window.focus.end.x = (sWidth / term->editor.font->Width) - 1;
    term->window.focus.end.y = (sHeight / term->editor.font->Height) - 1;


    iTerminalResetCursor(term);

    term->strings = psRingBufNew(term->window.focus.end.y);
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
                      term->editor.fColor,
                      term->editor.bColor,
                      term->window.sBorderThickness);

    short sWidth = sAreaWidth(&term->item.area);
    short sHeight = sAreaHeight(&term->item.area);

    term->window.focus.end.x = (sWidth / term->editor.font->Width) - 1;
    term->window.focus.end.y = (sHeight / term->editor.font->Height) - 1;

    vTerminalPomptLastLines(term);
    return 0;
}

int iTermWipe(void *pvItm)
{
    psTerm term = (psTerm)pvItm;
    assert(eGUI_ITEM_TERM == term->item.type);
    int ret = 0;
    ret = iGuiFillArea(&term->item.area, term->editor.bColor); /* filling */
    return ret;
}

sArea sAreaGetFromItem(void *pvItm)
{
    return ((sGuiItem *)pvItm)->area;
}
