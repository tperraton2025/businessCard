#ifndef S_STRING_H
#define S_STRING_H

typedef struct sString *psString;
typedef const struct sString *pcsString;

psString psStringNew(const char *const str);

void sStringFree(struct sString *psTxt);

const char *sStringData(const struct sString *const str);
unsigned int uiStringLen(const struct sString *const str);
unsigned int uiStringMaxLen(void);

extern  const struct sString* const psTabStr;

#endif