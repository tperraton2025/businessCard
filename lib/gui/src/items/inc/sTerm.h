#ifndef Terminal_H
#define Terminal_H

#include <sArea.h>
#include <sItem.h>
#include <sString.h>

typedef struct sTerm *psTerm;

typedef int (*iTerminalFunc)(psTerm);
typedef int (*iTerminalFuncArg)(psTerm, void **, int);

void *psTermNew(struct sItem *psItem);
void vTerminalfree(void *);
int iTerminalPrintf(void *, const char *);

int iTermPrompt(void *);

int iTerminalWipe(void *);
int iTerminalDraw(void *);

#endif