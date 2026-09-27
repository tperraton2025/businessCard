#ifndef S_STRING_H
#define S_STRING_H
 
#include <stdint.h> 
#include <stddef.h>

typedef struct sString *psString;
typedef const struct sString *pcsString;

psString psStringNew(const char *const str, unsigned int uiLen);

void sStringFree(struct sString *psTxt);

const char *sStringData(const struct sString *const str);
unsigned int uiStringLen(const struct sString *const str);
unsigned int uiStringMaxLen(void);

int iStringAppend(struct sString *psString, const char *const str);
int iStringAppendChar(struct sString *str, const char chr);
int iStringClear(struct sString *str);

#endif