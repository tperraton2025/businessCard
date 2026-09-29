#ifndef _S_CLOCK_H
#define _S_CLOCK_H

#include <gPort.h>
#include <runtime.h>
#include <sArea.h>
#include <sGui.h>
#include <sItem.h>
#include <sRgb.h>

#include <sString.h>
#include <stdio.h>
#include <string.h>

#include <fonts.h>
#include <core_util.h>


typedef struct sClk *psClk;

void *psClkNew(struct sItem *psItem);
int32_t iClockTick(struct sClk *psClk);
int32_t iClockDraw(void *pvItm);

#endif 