#include <core_assert.h>
#include <gPort.h>
#include <runtime.h>
#include <sArea.h>
#include <sGui.h>
#include <sItem.h>
#include <sRgb.h>
#include <sTerm.h>

#include <sBuf.h>
#include <sPoint.h>
#include <sString.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <ansi.h>
#include <core_util.h>
#include <fonts.h>

typedef struct
{
    short sLine;
    short sColn;
} sCursor;

typedef struct sTerm
{
    sItem sItem;

    short sThick;
    sArea sAreaTxt;
    sArea focus;

    const sFont *sFontUsed;
    sCursor sCursor;
    const sRgb *cpsRgbFrnt;
    const sRgb *cpsRgbText;
    const sRgb *cpsRgbBack;

    psString sString;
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

/** private GUI api */

static uint32_t iTerminalParseChar(psTerm psTerm, const char *chr);
static uint32_t iTerminalParseAnsiTextMode(psTerm psTerm, const char *chr);
static uint32_t iTerminalParseAnsi(psTerm psTerm, const char *chr);

static int32_t iTerminalResetCursor(psTerm psTerm);
static int32_t iTerminalWipeText(psTerm psTerm);
static int32_t iTerminalMoveCursor(psTerm psTerm, short line, short coln);
static int32_t iTerminalDrawString(psTerm psTerm, struct sString *psString);
static void vTerminalPomptLastLines(psTerm psTerm);

sArea iAreaTerminalGetStringArea(psTerm psTerm);
sArea sAreaTerminalGetTextArea(psTerm psTerm);

uint32_t iTerminalFlush(psTerm psTerm)
{
    if (uiStringLen(psTerm->sString))
    {
        iTerminalDrawString(psTerm, psTerm->sString);
        iTerminalMoveCursor(psTerm,
                            psTerm->sCursor.sLine,
                            psTerm->sCursor.sColn + uiStringLen(psTerm->sString));
        iStringClear(psTerm->sString);
    }
    return 0;
}

static int32_t iTerminalParseString(psTerm psTerm,
                                    const struct sString *const psStr)
{
    int32_t ret = iStringSanityCheck(psStr);
    assert(0U == uiStringLen(psTerm->sString));

    if (!ret)
    {
        uint16_t usCharOffset = 0U;
        uint32_t len = uiStringLen(psStr);

        for (; usCharOffset < len;)
        {
            usCharOffset += iTerminalParseChar(psTerm, &sStringData(psStr)[usCharOffset]);
        }
        if (uiStringLen(psTerm->sString))
        {
            iTerminalFlush(psTerm);
        }
    }

    return ret;
}

/** private functions */

static int32_t iTerminalResetCursor(psTerm psTerm)
{
    psTerm->sCursor.sLine = 1;
    psTerm->sCursor.sColn = 1;

    return 0;
}

static int32_t iTerminalWipeText(psTerm psTerm)
{
    int32_t ret = 0;

    sArea sAreaWipe = psTerm->sAreaTxt;

    ret = iItemFillArea(&psTerm->sItem,
                        &sAreaWipe,
                        psTerm->cpsRgbBack);

    psTerm->sAreaTxt.end.sX = psTerm->sThick;
    psTerm->sAreaTxt.end.sY = psTerm->sThick;
    psTerm->sAreaTxt.start.sX = psTerm->sThick;
    psTerm->sAreaTxt.start.sY = psTerm->sThick;

    iTerminalResetCursor(psTerm);

    return ret;
}

static void vTerminalPomptLastLines(psTerm psTerm)
{

    iTerminalResetCursor(psTerm);

    uint32_t strcnt = iRingBufItemsCount(psTerm->strings);
    uint32_t maxLns = psTerm->focus.end.sY;
    uint32_t frstLine = (strcnt > maxLns ? strcnt - maxLns : 0);

    if (strcnt)
    {
        psString str = NULL;
        for (uint32_t ii = frstLine;
             ii < strcnt;
             ii++)
        {
            str = (psString)pvRingBufPeek(psTerm->strings, ii);
            if (!str)
            {
                break;
            }
            iTerminalParseString(psTerm, str);
        }
    }
}

sArea iTerminalGetStringArea(psTerm psTerm, psString psString)
{
    sArea sAreaForChr = {0};
    sArea *sAreaFocus = &psTerm->focus;
    const sFont *sFontUsed = psTerm->sFontUsed;
    sCursor *psCursor = &psTerm->sCursor;

    short sXStart = psTerm->sItem.sPos.sX;
    short sYStart = psTerm->sItem.sPos.sY;

    sXStart += (psCursor->sColn - sAreaFocus->start.sX) * sFontUsed->usWidth;
    sYStart += (psCursor->sLine - sAreaFocus->start.sY) * sFontUsed->usHeight;

    if ((sXStart < (short)0) ||
        (sYStart < (short)0))
    {
        assert(0);
        return sAreaForChr;
    }

    sAreaForChr.start.sX = sXStart;
    sAreaForChr.start.sY = sYStart;
    sAreaForChr.end.sY = sYStart + sFontUsed->usHeight;
    sAreaForChr.end.sX = sXStart + sFontUsed->usWidth * uiStringLen(psString);

    return sAreaForChr;
}

sArea sAreaTerminalGetTextArea(psTerm psTerm)
{
    sArea sAreaForText = {0};

    short sXStart = psTerm->sItem.sPos.sX;
    short sYStart = psTerm->sItem.sPos.sY;

    if ((sXStart < (short)0) ||
        (sYStart < (short)0))
    {
        assert(0);
        return sAreaForText;
    }

    sAreaForText.start.sX = sXStart;
    sAreaForText.start.sY = sYStart;
    sAreaForText.end.sX = sXStart + sAreaWidth(&psTerm->sItem.sArea);
    sAreaForText.end.sY = sYStart + sAreaHeight(&psTerm->sItem.sArea);

    iAreaShrink(&sAreaForText, psTerm->sThick);

    return sAreaForText;
}

static int32_t iTerminalMoveCursor(psTerm psTerm, short line, short coln)
{
    if ((line < (short)0) || (coln < (short)0))
    {
        return -1;
    }

    psTerm->sCursor.sLine = line;
    psTerm->sCursor.sColn = coln;

    return 0;
}

static uint32_t iTerminalParseAnsiTextMode(psTerm psTerm, const char *chr)
{
    for (uint32_t ii = 0;
         ii < sizeof(ansiColors) / sizeof(ansiColors[0]);
         ii++)
    {
        uint32_t len = strlen(ansiColors[ii].str);
        if (!strncmp(ansiColors[ii].str, chr, len))
        {
            psTerm->cpsRgbFrnt = ansiColors[ii].color;
            return len;
        }
    }
    return 0;
}

static uint32_t iTerminalParseAnsi(psTerm psTerm, const char *chr)
{
    uint32_t mode;
    uint32_t color;
    if (2 == sscanf((const char *)chr, ANSI_TMOD_FMT, &mode, &color))
    {
        return iTerminalParseAnsiTextMode(psTerm, chr);
    }

    if (1 == sscanf((const char *)chr, ERASE_FMT, &mode))
    {
        iTerminalWipeText(psTerm);
        void *string = NULL;

        do
        {
            string = pvRingBufPopFirst(psTerm->strings);
            if (string)
            {
                vStringFree(string);
                string = pvRingBufPopFirst(psTerm->strings);
            }
        } while (string);

        return (uint32_t)(strchr(chr, 'J') + 1U - chr);
    }

    return 1;
}

int32_t iTerminalDrawString(psTerm psTerm, struct sString *psString)
{
    sArea sAreaChar = iTerminalGetStringArea(psTerm, psString);

    if (sAreaChar.end.sX > psTerm->sAreaTxt.end.sX)
    {
        psTerm->sAreaTxt.end.sX = sAreaChar.end.sX;
    }
    if (sAreaChar.end.sY > psTerm->sAreaTxt.end.sY)
    {
        psTerm->sAreaTxt.end.sY = sAreaChar.end.sY;
    }
    if (sAreaChar.start.sX < psTerm->sAreaTxt.start.sX)
    {
        psTerm->sAreaTxt.start.sX = sAreaChar.start.sX;
    }
    if (sAreaChar.start.sY < psTerm->sAreaTxt.start.sY)
    {
        psTerm->sAreaTxt.start.sY = sAreaChar.start.sY;
    }

    iRenderSetFColor(psTerm->sItem.psRender, psTerm->cpsRgbFrnt);
    iRenderSetBColor(psTerm->sItem.psRender, psTerm->cpsRgbBack);

    return iItemDrawString(&psTerm->sItem, &sAreaChar, psString);
}

uint32_t iTerminalParseChar(psTerm psTerm, const char *chr)
{
    switch (*chr)
    {
    case '\n':
    {
        assert(!iTerminalFlush(psTerm));
        assert(!iTerminalMoveCursor(psTerm, psTerm->sCursor.sLine + 1, 1));
        return 1;
    }
    case '\r':
    {
        assert(!iTerminalMoveCursor(psTerm, psTerm->sCursor.sLine, 1));
        return 1;
    }
    case '\e':
    {
        assert(!iTerminalFlush(psTerm));
        return iTerminalParseAnsi(psTerm, chr);
    }
    default:
    {
        if (psTerm->sFontUsed->get(*chr))
        {
            if (iStringAppendChar(psTerm->sString, *chr))
            {
                iTerminalFlush(psTerm);
                iStringAppendChar(psTerm->sString, *chr);
            }
        }
        return 1;
    }
    }
}

int32_t iTerminalPrintf(void *pvItm, const char *const str)
{
    psTerm psTerm = (psTerminal)pvItm;
    assert(eGUI_ITEM_TERM == psTerm->sItem.type);

    if (!iRingBufSpaceLeft(psTerm->strings))
    {
        vStringFree(pvRingBufPopFirst(psTerm->strings));
        iTerminalWipeText(psTerm);
    }

    iRingBufPushFront(psTerm->strings, psStringNew(str, 0));

    vTerminalPomptLastLines(psTerm);
    return 0;
}

int32_t iTerminalDraw(void *pvItm)
{
    psTerm psTerm = (psTerminal)pvItm;

    assert(eGUI_ITEM_TERM == psTerm->sItem.type);

    iLcdSetArea(psTerm->sItem.psLcd, &psTerm->sItem.sArea);

    iItemDrawWindow(&psTerm->sItem,
                    psTerm->sThick,
                    psTerm->cpsRgbFrnt,
                    psTerm->cpsRgbBack);

    short sWidth = sAreaWidth(&psTerm->sItem.sArea);
    short sHeight = sAreaHeight(&psTerm->sItem.sArea);

    psTerm->focus.end.sX = (sWidth / psTerm->sFontUsed->usWidth) - 1;
    psTerm->focus.end.sY = (sHeight / psTerm->sFontUsed->usHeight) - 1;

    vTerminalPomptLastLines(psTerm);
    return 0;
}

void *psTermNew(struct sItem *psItem)
{
    psTerm psTerm = malloc(sizeof(sTerm));
    memset(psTerm, 0, sizeof(sTerm));

    memcpy(&psTerm->sItem, psItem, sizeof(struct sItem));

    psTerm->sItem.type = eGUI_ITEM_TERM;

    short sWidth = sAreaWidth(&psTerm->sItem.sArea);
    short sHeight = sAreaHeight(&psTerm->sItem.sArea);

    psTerm->sThick = 1;
    psTerm->sFontUsed = psFontGetDefault();
    psTerm->cpsRgbBack = &blk;
    psTerm->cpsRgbFrnt = &wte;

    psTerm->focus.end.sX = (sWidth / psTerm->sFontUsed->usWidth) - 1;
    psTerm->focus.end.sY = (sHeight / psTerm->sFontUsed->usHeight) - 1;

    iTerminalResetCursor(psTerm);

    psTerm->strings = psRingBufNew(psTerm->focus.end.sY);

    psTerm->sString = psStringNew(NULL, 8U);
    assert(psTerm->strings);

    psTerm->sAreaTxt.end.sX = psTerm->sThick;
    psTerm->sAreaTxt.end.sY = psTerm->sThick;
    psTerm->sAreaTxt.start.sX = psTerm->sThick;
    psTerm->sAreaTxt.start.sY = psTerm->sThick;

    return (void *)psTerm;
}

void vTerminaFree(void *pvItm)
{
    psTerm psTerm = (psTerminal)pvItm;
    vRingBufFree(psTerm->strings);
    free(psTerm);
}