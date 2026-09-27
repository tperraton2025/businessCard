#include <ansi.h>
#include <sString.h>
#include <stdio.h>
#include <string.h>
#include <taskHelpers.h>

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

const char demoTitle[] = "Terminal\n";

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
    size += sizeof("[" ANSI_TMOD_GREEN "OK" ANSI_TMOD_WHITE "]");
    size += timestamp ? strlen(" 00:00:00 ") : 0;
    size += strnlen(str, uiStringMaxLen());
    size += 1;
    return size;
}

unsigned int vLogHeader(sLogMsg *ret)
{
    return sprintf(ret->msg, "%s", pccLogHeader[ret->lvl]);
}

unsigned int vLogTimeStamp(sLogMsg *ret,
                           int offset,
                           unsigned int timestamp)
{
    return sprintf(ret->msg + offset,
                   " %2.2u:%2.2u:%2.2u ",
                   ((timestamp / 1000) / 3600) % 24,
                   ((timestamp / 1000) / 60) % 60,
                   (timestamp / 1000) % 60);
}

const char *pccLogGet(void *ptr)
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

    int offset = vLogHeader(ret);

    if (timestamp)
    {
        offset += vLogTimeStamp(ret, offset, timestamp);
    }

    offset += sprintf(ret->msg + offset,
                      "%.*s\n",
                      size - offset,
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

struct sRun
{
    osThreadId id;
    void *attr;
};

struct sRun *psRunNew(const osThreadDef_t *thdef,
                      unsigned int attrSz)
{
    struct sRun *ret = malloc(sizeof(struct sRun));
    assert(ret);
    memset(ret, 0, sizeof(struct sRun));

    ret->attr = malloc(attrSz);
    assert(ret->attr);
    memset(ret->attr, 0, attrSz);

    ret->id = osThreadCreate(thdef, NULL);

    return ret;
}

void vRunFree(struct sRun *run)
{
    free(run->attr);
    free(run);
}

void *pvRunAttr(struct sRun *run)
{
    return (run)->attr;
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    while (1)
    {
    }
}
