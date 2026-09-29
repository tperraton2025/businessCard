#ifndef S_EDITOR_H
#define S_EDITOR_H

#include <enum.h>
#include <fonts.h>
#include <sArea.h>
#include <sRgb.h>
#include <sString.h>
#include <stdint.h> 

typedef struct sRender *psRender;

psRender psRenderNew(const sArea *,
                     psRgbFrm,
                     uint32_t);

int32_t iRenderChar(psRender, const char);
int32_t iRenderRectangle(psRender, const sArea *);

int32_t iRenderEnlageFont(psRender);
int32_t iRenderShrinkFont(psRender);

int32_t iRenderSwapColor(psRender, const sArea *);

int32_t iRenderAcquirePixBuff(psRender, struct sBuf **);
int32_t iRenderSetArea(psRender, const sArea *);

int32_t iRenderFillBuffer(struct sRender *, const sRgb *);
int32_t iRenderSetFColor(psRender, const sRgb *);
int32_t iRenderSetBColor(psRender, const sRgb *);
int32_t iRenderString(psRender, struct sString *);

void vRenderFree();

#endif
