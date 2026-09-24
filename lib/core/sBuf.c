#include <gPort.h>
#include <string.h>

typedef struct sBuf
{
    unsigned short size;
    unsigned char *data;
} sBuf;

struct sBuf *psBufNew(unsigned int size)
{
    struct sBuf *ret = malloc(sizeof(struct sBuf));
    if (ret)
    {
        memset(ret, 0, sizeof(struct sBuf));
        ret->data = malloc(size * sizeof(void *));

        if (ret->data)
        {
            memset(ret->data, 0, size * sizeof(void *));
            ret->size = size;
        }
        else
        {
            free(ret);
            ret = NULL;
        }
    }
    return ret;
}

void vBufFree(struct sBuf *buf)
{
    assert(buf);
    assert(buf->data);
    free(buf->data);
    free(buf);
}

unsigned short usBufSize(struct sBuf *buf)
{
    return buf->size;
}

unsigned char *pucBufData(struct sBuf *buf)
{
    return buf->data;
}

typedef struct sRingBuf
{
    unsigned int head;
    unsigned int tail;
    unsigned int len;
    unsigned int count;
    void **data;
} sRingBuf;

struct sRingBuf *psRingBufNew(unsigned int len)
{
    assert(len);

    struct sRingBuf *ret = malloc(sizeof(struct sRingBuf));
    assert(ret);

    memset(ret, 0, sizeof(struct sRingBuf));
    ret->data = malloc(len * sizeof(void *));

    assert(ret->data);
    memset(ret->data, 0, len * sizeof(void *));
    ret->len = len;

    return ret;
}

void vRingBufFree(struct sRingBuf *psRBuf)
{
    assert(psRBuf);
    assert(psRBuf->data);

    for (unsigned int ii = 0; ii < psRBuf->len; ii++)
    {
        if (psRBuf->data[ii])
        {
            free(psRBuf->data[ii]);
        }
    }

    free(psRBuf->data);
    free(psRBuf);
}

int iRingBufPushFront(struct sRingBuf *psRBuf, void *pvIt)
{
    assert(psRBuf);
    assert(pvIt);

    if (psRBuf->data[psRBuf->head])
    {
        return -1;
    }

    psRBuf->count++;
    psRBuf->data[psRBuf->head] = pvIt;
    psRBuf->head = (psRBuf->head + 1) % psRBuf->len;
    return 0;
}

int iRingBufPushBack(struct sRingBuf *psRBuf, void *pvIt)
{
    if (psRBuf->data[psRBuf->tail])
    {
        return -1;
    }

    psRBuf->count++;
    psRBuf->data[psRBuf->tail] = pvIt;
    psRBuf->tail = psRBuf->tail ? psRBuf->tail - 1 : (psRBuf->len - 1);
    return 0;
}

void *pvRingBufPopLast(struct sRingBuf *psRBuf)
{
    void *ret = NULL;
    if (psRBuf->data[psRBuf->head])
    {
        psRBuf->count--;
        ret = psRBuf->data[psRBuf->head];
        psRBuf->data[psRBuf->head] = NULL;
        psRBuf->head = psRBuf->head ? psRBuf->head - 1 : (psRBuf->len - 1);
    }
    return ret;
}

void *pvRingBufPopFirst(struct sRingBuf *psRBuf)
{
    void *ret = NULL;
    if (psRBuf->data[psRBuf->tail])
    {
        psRBuf->count--;
        ret = psRBuf->data[psRBuf->tail];
        psRBuf->data[psRBuf->tail] = NULL;
        psRBuf->tail = (psRBuf->tail + 1) % psRBuf->len;
    }
    return ret;
}

void vRingBufForeach(struct sRingBuf *psRBuf, void(func)(void *))
{
    unsigned int index = psRBuf->tail;

    for (unsigned int ii = 0;
         ii < psRBuf->count;
         ii++)
    {
        func(psRBuf->data[index]);
        index = (index + 1) % psRBuf->len;
    }
}

void *pvRingBufPeek(struct sRingBuf *psRBuf, unsigned int offset)
{
    return psRBuf->data[(psRBuf->tail + offset) % psRBuf->len];
}

int iRingBufSpaceLeft(struct sRingBuf *psRBuf)
{
    return psRBuf->len - psRBuf->count;
}

int iRingBufItemsCount(struct sRingBuf *psRBuf)
{
    return psRBuf->count;
}