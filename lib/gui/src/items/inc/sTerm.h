#ifndef Terminal_H
#define Terminal_H

#include <sArea.h>
#include <sString.h>

typedef struct sTerm *psTerm;

typedef int (*iTerminalFunc)(psTerm);
typedef int (*iTerminalFuncArg)(psTerm, void **, int);

void *psTermNew(const sArea *);
void vTerminalfree(void *);
int iTerminalPrintf(void *, const char *);

int iTermPrompt(void *);

int iTermWipe(void *);
int iTermDraw(void *);

#endif