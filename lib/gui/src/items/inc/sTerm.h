#ifndef Terminal_H
#define Terminal_H

#include <sArea.h>
#include <sItem.h>
#include <sString.h>

typedef struct sTerm *psTerm;

typedef int32_t (*iTerminalFunc)(psTerm);
typedef int32_t (*iTerminalFuncArg)(psTerm, void **, int);

void *psTermNew(struct sItem *psItem);
void vTerminalfree(void *);
int32_t iTerminalPrintf(void *, const char*);

int32_t iTermPrompt(void *);

int32_t iTerminalWipe(void *);
int32_t iTerminalDraw(void *);

#endif