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
                     unsigned int);

int iRenderChar(psRender, const char);
int iRenderRectangle(psRender, const sArea *);

int iRenderEnlageFont(psRender);
int iRenderShrinkFont(psRender);

int iRenderSwapColor(psRender, const sArea *);

int iRenderAcquirePixBuff(psRender, struct sBuf **);
int iRenderSetArea(psRender, const sArea *);

int iRenderFillBuffer(struct sRender *, const sRgb *);
int iRenderSetFColor(psRender, const sRgb *);
int iRenderSetBColor(psRender, const sRgb *);
int iRenderString(psRender, struct sString *);

void vRenderFree();

#endif
