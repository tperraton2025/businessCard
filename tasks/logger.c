#include <ansi.h>
#include <helper.h>
#include <sString.h>
#include <sTime.h>
#include <stdio.h>
#include <string.h>
#include <core_assert.h>

#include <rtc.h>

struct sTaskMsg
{
    eTaskEnum id;
    void *data;
};

// TODO
unsigned int uiLogPost(struct sLogMsg *log);

int iTaskMsgQueue(osMessageQId *psQue,
                  unsigned int uiQus,
                  unsigned int uiIts)
{
    osMessageQDef_t queueDef = {.item_sz = uiIts, .queue_sz = uiQus};
    *psQue = osMessageCreate(&queueDef, NULL);
    return (NULL == *psQue);
}

static eTaskEnum eTaskEnumMin = eLOG_LEVEL_INFO;

typedef struct sLogMsg
{
    char *msg;
    eTaskEnum lvl;
} sLogMsg;

const char *pccLogHeader[eLOG_LEVEL_STOP] = {
    "",
    "[" ANSI_TMOD_YELLOW "DBG" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_GREEN "OK" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "ERROR" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "FATAL ERROR" ANSI_TMOD_WHITE "]"};

unsigned int vLogSize(const char *const str,
                      unsigned int severity,
                      unsigned int timestamp)
{
    unsigned int size = 0;
    size += strlen(pccLogHeader[severity]);
    size += timestamp ? uiTimeStampLen() : 0;
    size += strlen(str);
    size += 1;

    assert(size < uiStringMaxLen());
    return size;
}

unsigned int vLogHeader(sLogMsg *ret, unsigned int size)
{
    return snprintf(ret->msg, size, "%s", pccLogHeader[ret->lvl]);
}

unsigned int vLogTimeStamp(sLogMsg *ret,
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

sLogMsg *vLogNew(const char *const str,
                 unsigned int severity,
                 unsigned int timestamp)
{
    assert(str && (eLOG_LEVEL_STOP > severity));

    sLogMsg *ret = pvPortMalloc(sizeof(sLogMsg));
    assert(ret);

    unsigned int size = vLogSize(str,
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

void vLogFree(struct sLogMsg *log)
{
    assert(log);
    assert(log->msg);
    vPortFree(log->msg);
    vPortFree(log);
}

void vLog(const char *const str,
          unsigned int severity,
          unsigned int timestamp)
{
    if (eTaskEnumMin > severity)
        return;

    sLogMsg *msg = vLogNew(str, severity, timestamp);
    uiLogPost(msg);
}

void vLogTimeMs(unsigned int uiMs,
                unsigned int severity)
{
    if (eTaskEnumMin > severity)
        return;

    char pcTimeMs[32] = "";
    sprintf(pcTimeMs, "duration: %u", uiMs);

    sLogMsg *msg = vLogNew(pcTimeMs, severity, 0);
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