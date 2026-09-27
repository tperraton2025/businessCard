

#include <sString.h>
#include <string.h>

#include <gPort.h>
#include <core_util.h>
#include <sRgb.h>

#define MAX_STRING_LEN (1024U - 1U)

typedef struct sString
{
    char *str;
    unsigned int len;
    unsigned int bufSize;
} sString;

psString psStringNew(const char *const str, unsigned int uiLen)
{

    unsigned int strLen = uiLen ? uiLen : strnlen(str, MAX_STRING_LEN);

    if (!strLen)
        return NULL;

    psString nStr = malloc(sizeof(sString));

    if (nStr)
    {
        nStr->str = malloc(strLen + 1U);
        if (nStr->str)
        {
            strcpy(nStr->str, str);
            nStr->len = str ? strLen : 0;
            nStr->bufSize = strLen + 1U;
            return nStr;
        }
        goto fail;
    }

fail:
    free(nStr);
    return NULL;
}

void sStringFree(struct sString *str)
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

int iStringAppendChar(struct sString *str, const char chr)
{
    if (str->bufSize <= str->len + 1)
    {
        return -1;
    }

    str->str[str->len++] = chr;
    str->str[str->len] = '\0';

    return 0;
}

int iStringClear(struct sString *str)
{
    str->str[0] = '\0';
    str->len = 0;

    return 0;
}

int iStringAppend(struct sString *psString, const char *const str)
{
    if (str && psString)
    {
        strncpy(psString->str + psString->len,
                str,
                psString->bufSize - psString->len);

        psString->len = strnlen(psString->str, psString->bufSize);
        return 0;
    }
    return -1;
}