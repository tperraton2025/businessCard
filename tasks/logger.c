#include <ansi.h>
#include <core_assert.h>
#include <sString.h>
#include <sTime.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <task_helpers.h>

#include <rtc.h>

struct sTaskMsg
{
    eEnum id;
    void *data;
};

// TODO
uint32_t uiLogPost(struct sLogMsg *log);
 

static eEnum eEnumMin = eLOG_LEVEL_INFO;

typedef struct sLogMsg
{
    char *msg;
    eEnum lvl;
} sLogMsg;

const char *pccLogHeader[eLOG_LEVEL_STOP] = {
    "",
    "[" ANSI_TMOD_YELLOW "DBG" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_GREEN "OK" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "ERROR" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "FATAL ERROR" ANSI_TMOD_WHITE "]"};

uint32_t vLogSize(const char *const str,
                  uint32_t severity,
                  uint32_t timestamp)
{
    uint32_t size = 0;
    size += strlen(pccLogHeader[severity]);
    size += timestamp ? uiTimeStampLen() : 0;
    size += strnlen(str, uiStringMaxLen() - size - 1);
    size += 1;

    assert(size < uiStringMaxLen());
    return size;
}

uint32_t vLogHeader(sLogMsg *ret, uint32_t size)
{
    return snprintf(ret->msg, size, "%s", pccLogHeader[ret->lvl]);
}

uint32_t vLogTimeStamp(sLogMsg *ret,
                       int offset)
{
    sTime sTime = {0};
    MX_RTC_GetTime(&sTime);
    return uiTimeStamp(&sTime, ret->msg + offset);
}

const char *pccLogGetStr(void *ptr)
{
    sLogMsg *log = (sLogMsg *)ptr;
    return log->msg;
}

psLogMsg vLogNew(const char *const str,
                 uint32_t severity,
                 uint32_t timestamp)
{
    assert(str && (eLOG_LEVEL_STOP > severity));

    sLogMsg *ret = pvPortMalloc(sizeof(sLogMsg));
    assert(ret);

    uint32_t size = vLogSize(str,
                             severity,
                             timestamp);
    ret->msg = pvPortMalloc(size);
    assert(ret->msg);

    ret->lvl = severity;

    int offset = vLogHeader(ret, size);

    if (timestamp)
    {
        offset += vLogTimeStamp(ret, offset);
    }

    offset += sprintf(ret->msg + offset,
                      "%s\n",
                      str);

    assert(offset <= size);
    return ret;
}

void vLogFree(sLogMsg *log)
{
    assert(log);
    assert(log->msg);
    vPortFree(log->msg);
    vPortFree(log);
}

void vLog(const char *const str,
          uint32_t severity,
          uint32_t timestamp)
{
    if (eEnumMin > severity)
        return;

    psLogMsg msg = vLogNew(str, severity, timestamp);
    uiLogPost(msg);
}

void vLogTimeMs(uint32_t uiMs,
                uint32_t severity)
{
    if (eEnumMin > severity)
        return;

    char pcTimeMs[32] = "";
    sprintf(pcTimeMs, "duration: %lu", uiMs);

    psLogMsg msg = vLogNew(pcTimeMs, severity, 0);
    uiLogPost(msg);
}

void vLogInit(void)
{
    const sTime sTime = {.Hours = 1};
    MX_RTC_SetTime(&sTime);
}

// #define HEAP_BYTE_STR_DEF "heap 1234567"
// #define HEAP_BYTE_STR_FMT "heap %6u"
// static char heapByteStr[] = HEAP_BYTE_STR_DEF;

// assert(sizeof(heapByteStr) > sprintf(heapByteStr, HEAP_BYTE_STR_FMT, xPortGetFreeHeapSize()));
// vLog(heapByteStr, eLOG_LEVEL_INFO, 0);

#define WATERMARK_DFT "max task name len 0123456"
#define WATERMARK_FMT "%s : stack %lu"

char pcWaterMarkLog[] = WATERMARK_DFT;

void vRunPostStackHighWaterMark(void)
{
    int len = sprintf(pcWaterMarkLog,
                      WATERMARK_FMT,
                      pcTaskGetName(NULL),
                      uxTaskGetStackHighWaterMark(NULL));
    assert(len < sizeof(pcWaterMarkLog));
    vLog(pcWaterMarkLog, eLOG_LEVEL_INFO, 0);
}
