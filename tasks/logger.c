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

static const eEnum eEnumMin = eLOG_LEVEL_INFO;

typedef struct sLogMsg
{
    char *msg;
    eEnum lvl;
} sLogMsg;

typedef uint32_t (*uiLogPoster)(const struct sLogMsg *const log);

uint32_t uiLogPostGui(const struct sLogMsg *const log);
uint32_t uiLogPostExtFlash(const struct sLogMsg *const log);

static uiLogPoster posters[] = {uiLogPostGui, uiLogPostExtFlash};
static uint8_t u8pind = 0;

static uint32_t uiLogPost(const struct sLogMsg *const log)
{
    assert(posters[u8pind]);
    while (!posters[u8pind](log))
    {
        u8pind++;
    }
    return 0;
}

const char *pccLogHeader[eLOG_LEVEL_STOP] = {
    "",
    "[" ANSI_TMOD_YELLOW "DBG" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_GREEN "OK" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "ERR" ANSI_TMOD_WHITE "]",
    "[" ANSI_TMOD_RED "OK" ANSI_TMOD_WHITE "]"};

static int32_t vLogStr(char *logstr,
                       size_t size,
                       const char *const str)
{
    int32_t ret = snprintf(logstr,
                           size,
                           "%s\n",
                           str);
    assert(ret > 0);
    return ret;
}

uint32_t vLogStrlen(const char *const str,
                    uint32_t severity,
                    uint32_t timestamp)
{
    uint32_t size = 0;
    size += strlen(pccLogHeader[severity]);
    size += timestamp ? uiTimeStampLen() : 0;
    size += strlen(str);
    size += sizeof("/n");

    assert(size < uiStringMaxLen());
    return size;
}

int32_t vLogHeader(sLogMsg *ret, uint32_t size)
{
    int32_t offset = snprintf(ret->msg, size, "%s", pccLogHeader[ret->lvl]);
    assert(offset > 0);
    return offset;
}

uint32_t vLogTimeStamp(sLogMsg *ret,
                       int32_t offset)
{
    sTime sTime = {0};
    MX_RTC_GetTime(&sTime);
    return uiTimeStamp(&sTime, ret->msg + offset);
}

const char *pccLogStr(const void *const ptr)
{
    sLogMsg *log = (sLogMsg *)ptr;
    return log->msg;
}

psLogMsg vLogNew(const char *const str,
                 uint32_t severity,
                 uint32_t timestamp)
{
    assert(str && (eLOG_LEVEL_STOP > severity));

    sLogMsg *ret = malloc(sizeof(sLogMsg));
    assert(ret);

    uint32_t size = vLogStrlen(str,
                               severity,
                               timestamp);
    ret->msg = malloc(size);
    assert(ret->msg);

    ret->lvl = severity;

    int32_t offset = vLogHeader(ret, size);

    if (timestamp)
    {
        offset += vLogTimeStamp(ret, offset);
    }

    offset += vLogStr(ret->msg + offset,
                      size - offset + 1,
                      str);

    assert(offset <= size);
    return ret;
}

void vLogFree(const sLogMsg *const log)
{
    assert(log);
    assert(log->msg);
    vPortFree((void *)log->msg);
    vPortFree((void *)log);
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

    snprintf(pcTimeMs,
             sizeof(pcTimeMs),
             "duration: %lu ms",
             uiMs);

    psLogMsg msg = vLogNew(pcTimeMs, severity, 0);
    uiLogPost(msg);
}

void vLogInit(void)
{
    const sTime sTime = {.Hours = 1};
    MX_RTC_SetTime(&sTime);
}

/**TODO fix this */
void vRunPostStackHighWaterMark(const char *const name)
{
    vLog_Gen_u32(name, uxTaskGetStackHighWaterMark(NULL));
}

void vRunPostFreeHeap(void)
{
    vLog_Gen_u32("free heap", xPortGetFreeHeapSize());
}

void vRunPostLowestFreeHeap(void)
{
    vLog_Gen_u32("lowest heap", xPortGetMinimumEverFreeHeapSize());
}

#define GENERIC_I32_STR_FMT "%s = %li"

void vLog_Gen_u32(const char *const pi8_label,
                  uint32_t u32_val)
{
    char pc_log_buffer[64];
    assert(sizeof(pc_log_buffer) > strnlen(pi8_label, sizeof(pc_log_buffer)));
    assert(1 < strnlen(pi8_label, sizeof(pc_log_buffer)));
    int32_t len = snprintf(pc_log_buffer,
                           sizeof(pc_log_buffer),
                           GENERIC_I32_STR_FMT,
                           pi8_label,
                           u32_val);

    assert(len < sizeof(pc_log_buffer));
    assert(len > 0);
    vLog(pc_log_buffer, eLOG_LEVEL_INFO, 0);
}

#define GENERIC_STRCAT_FMT "%s%s"

void vLog_Gen_strcat(const char *const pi8_str1,
                     const char *const pi8_str2,
                     uint32_t logLevel,
                     uint32_t timeStamp)
{
    char pc_log_buffer[64];
    int32_t len = snprintf(pc_log_buffer,
                           sizeof(pc_log_buffer),
                           GENERIC_STRCAT_FMT,
                           pi8_str1,
                           pi8_str2);

    assert(len < sizeof(pc_log_buffer));
    assert(len > 0);
    vLog(pc_log_buffer, logLevel, timeStamp);
}
