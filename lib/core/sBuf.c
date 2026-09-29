#include <gPort.h>
#include <core_assert.h>
#include <string.h>

typedef struct sBuf
{
    unsigned int uiSize;
    unsigned int uiLoad;
    unsigned char *pucData;
} sBuf;

struct sBuf *psBufNew(unsigned int size)
{
    struct sBuf *ret = malloc(sizeof(struct sBuf));
    if (ret)
    {
        memset(ret, 0, sizeof(struct sBuf));
        ret->pucData = malloc(size * sizeof(void *));

        if (ret->pucData)
        {
            memset(ret->pucData, 0, size * sizeof(void *));
            ret->uiSize = size;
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
    assert(buf->pucData);
    free(buf->pucData);
    free(buf);
}

unsigned int* uiBufSize(struct sBuf *buf)
{
    return &buf->uiSize;
}

unsigned int* uiBufLoad(struct sBuf *buf)
{
    return &buf->uiLoad;
}

unsigned char *pucBufData(struct sBuf *buf)
{
    return buf->pucData;
}

typedef struct sRingBuf
{
    unsigned int uiHead;
    unsigned int uiTail;
    unsigned int uiLen;
    unsigned int uiCount;
    void **ppvData;
} sRingBuf;

struct sRingBuf *psRingBufNew(unsigned int len)
{
    assert(len);

    struct sRingBuf *ret = malloc(sizeof(struct sRingBuf));
    assert(ret);

    memset(ret, 0, sizeof(struct sRingBuf));
    ret->ppvData = malloc(len * sizeof(void *));

    assert(ret->ppvData);
    memset(ret->ppvData, 0, len * sizeof(void *));
    ret->uiLen = len;

    return ret;
}

void vRingBufFree(struct sRingBuf *psRBuf)
{
    assert(psRBuf);
    assert(psRBuf->ppvData);

    for (unsigned int ii = 0; ii < psRBuf->uiLen; ii++)
    {
        if (psRBuf->ppvData[ii])
        {
            free(psRBuf->ppvData[ii]);
        }
    }

    free(psRBuf->ppvData);
    free(psRBuf);
}

int iRingBufPushFront(struct sRingBuf *psRBuf, void *pvIt)
{
    assert(psRBuf);
    assert(pvIt);

    if (psRBuf->ppvData[psRBuf->uiHead])
    {
        return -1;
    }

    psRBuf->uiCount++;
    psRBuf->ppvData[psRBuf->uiHead] = pvIt;
    psRBuf->uiHead = (psRBuf->uiHead + 1) % psRBuf->uiLen;
    return 0;
}

int iRingBufPushBack(struct sRingBuf *psRBuf, void *pvIt)
{
    if (psRBuf->ppvData[psRBuf->uiTail])
    {
        return -1;
    }

    psRBuf->uiCount++;
    psRBuf->ppvData[psRBuf->uiTail] = pvIt;
    psRBuf->uiTail = psRBuf->uiTail ? psRBuf->uiTail - 1 : (psRBuf->uiLen - 1);
    return 0;
}

void *pvRingBufPopLast(struct sRingBuf *psRBuf)
{
    void *ret = NULL;
    if (psRBuf->ppvData[psRBuf->uiHead])
    {
        psRBuf->uiCount--;
        ret = psRBuf->ppvData[psRBuf->uiHead];
        psRBuf->ppvData[psRBuf->uiHead] = NULL;
        psRBuf->uiHead = psRBuf->uiHead ? psRBuf->uiHead - 1 : (psRBuf->uiLen - 1);
    }
    return ret;
}

void *pvRingBufPopFirst(struct sRingBuf *psRBuf)
{
    void *ret = NULL;
    if (psRBuf->ppvData[psRBuf->uiTail])
    {
        psRBuf->uiCount--;
        ret = psRBuf->ppvData[psRBuf->uiTail];
        psRBuf->ppvData[psRBuf->uiTail] = NULL;
        psRBuf->uiTail = (psRBuf->uiTail + 1) % psRBuf->uiLen;
    }
    return ret;
}

void vRingBufForeach(struct sRingBuf *psRBuf, void(func)(void *))
{
    unsigned int index = psRBuf->uiTail;

    for (unsigned int ii = 0;
         ii < psRBuf->uiCount;
         ii++)
    {
        func(psRBuf->ppvData[index]);
        index = (index + 1) % psRBuf->uiLen;
    }
}

void *pvRingBufPeek(struct sRingBuf *psRBuf, unsigned int offset)
{
    return psRBuf->ppvData[(psRBuf->uiTail + offset) % psRBuf->uiLen];
}

int iRingBufSpaceLeft(struct sRingBuf *psRBuf)
{
    return psRBuf->uiLen - psRBuf->uiCount;
}

int iRingBufItemsCount(struct sRingBuf *psRBuf)
{
    return psRBuf->uiCount;
}