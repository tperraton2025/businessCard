
#include <sString.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <core_assert.h>
#include <core_util.h>
#include <gPort.h>
#include <sRgb.h>

#define MAX_STRING_LEN (1024U - 1U)

typedef struct sString
{
    char *str;
    uint32_t len;
    uint32_t bufSize;
} sString;

psString psStringNew(const char *const str, uint32_t uiBuffSize)
{
    uint32_t strLen = uiBuffSize ? uiBuffSize : strnlen(str, MAX_STRING_LEN) + 1;

    assert(strLen);

    psString nStr = malloc(sizeof(sString));

    if (nStr)
    {
        nStr->bufSize = strLen;
        nStr->str = malloc(nStr->bufSize);

        if (nStr->str)
        {
            strcpy(nStr->str, str);
            nStr->len = str ? strLen : 0;
            return nStr;
        }
        goto fail;
    }

fail:
    free(nStr);
    return NULL;
}

void vStringFree(struct sString *str)
{
    if (str->str)
    {
        free(str->str);
    }
    free(str);
}

uint32_t uiStringLen(const struct sString *const str)
{
    if (str)
    {
        return str->len;
    }
    return (uint32_t)0U;
}

uint32_t uiStringMaxLen(void)
{
    return (uint32_t)MAX_STRING_LEN;
}

const char *sStringData(const struct sString *const str)
{
    return str->str;
}

int32_t iStringAppendChar(struct sString *str, const char chr)
{
    if (str->bufSize <= str->len + 1)
    {
        return -1;
    }

    str->str[str->len++] = chr;
    str->str[str->len] = '\0';

    return 0;
}

int32_t iStringClear(struct sString *str)
{
    str->str[0] = '\0';
    str->len = 0;

    return 0;
}

int32_t iStringAppend(struct sString *psString, const char *const str)
{
    if (str && psString)
    {
        strncpy(psString->str + psString->len,
                (const char *)str,
                psString->bufSize - psString->len);

        psString->len = strnlen(psString->str, psString->bufSize);
        return 0;
    }
    return -1;
}

int32_t iStringSanityCheck(const struct sString *const psString)
{
    if (!psString)
    {
        return -1;
    }
    if (uiStringLen(psString) > uiStringMaxLen())
    {
        return -1;
    }
    return 0;
}