#include <ansi.h>
#include <main.h>
#include <sString.h>
#include <stdio.h>
#include <string.h>
#include <helper.h>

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
