#include <ansi.h>
#include <helper.h>
#include <main.h>
#include <sString.h>
#include <stdio.h>
#include <string.h>
#include <core_assert.h>

struct sTaskMsg
{
    eTaskEnum id;
    void *data;
};

// TODO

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

void vRunnerFree(struct sRun *run)
{
    free(run->attr);
    free(run);
}

void *pvRunAttr(struct sRun *run)
{
    return (run)->attr;
}

osThreadId psThreadFromRunner(psRun psRun)
{
    return psRun->id;
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    while (1)
    {
    }
}
