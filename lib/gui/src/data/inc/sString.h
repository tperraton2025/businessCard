#ifndef S_STRING_H
#define S_STRING_H

#include <stddef.h>
#include <stdint.h>

typedef struct sString *psString;
typedef const struct sString *pcsString;

psString psStringNew(const char *const str, uint32_t uiLen);

void vStringFree(struct sString *psTxt);

const char *sStringData(const struct sString *const str);
uint32_t uiStringLen(const struct sString *const str);
uint32_t uiStringMaxLen(void);

int32_t iStringAppend(struct sString *psString, const char *const str);
int32_t iStringAppendChar(struct sString *str, const char chr);
int32_t iStringClear(struct sString *str);

int32_t iStringSanityCheck(const struct sString *const psString);
#endif