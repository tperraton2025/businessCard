

#include <sString.h>
#include <string.h>

#include <gPort.h>
#include <sRgb.h>

#define MAX_STRING_LEN (1024U - 1U)

typedef struct sString
{
    char *str;
    unsigned int len;
    unsigned int bufSize;
} sString;

psString psStringNew(const char *const str)
{
    unsigned int strLen = strnlen(str, MAX_STRING_LEN);

    psString nStr = malloc(sizeof(sString));

    if (nStr)
    {
        nStr->str = malloc(strLen + 1U);
        if (nStr->str)
        {
            strcpy(nStr->str, str);
            nStr->len = strLen;
            nStr->bufSize = strLen + 1U;
            return nStr;
        }
        goto fail;
    }

fail:
    free(nStr);
    return NULL;
}

void sStringFree(struct sString * str)
{
    if (str->str)
    {
        free(str->str);
    }
    free(str);
}

unsigned int uiStringLen(const struct sString *const str)
{
    if (str)
    {
        return str->len;
    }
    return (unsigned int)0U;
}

unsigned int uiStringMaxLen(void)
{
    return (unsigned int)MAX_STRING_LEN;
}

const char *sStringData(const struct sString *const str)
{
    return str->str;
}

const sString tab = {.str = "    ", .len = sizeof("    "), .bufSize = sizeof("    ") + 1};
const struct sString* const psTabStr = &tab;