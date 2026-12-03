#include <gPort.h>
#include <core_assert.h>
#include <stdint.h>
#include <string.h>

typedef struct sBuf
{
    uint32_t uiSize;
    uint32_t uiLoad;
    uint8_t *pucData;
} sBuf;

struct sBuf *psBufNew(uint32_t size)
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

uint32_t* uiBufSize(struct sBuf *buf)
{
    return &buf->uiSize;
}

uint32_t* uiBufLoad(struct sBuf *buf)
{
    return &buf->uiLoad;
}

uint8_t *pucBufData(struct sBuf *buf)
{
    return buf->pucData;
}

typedef struct sRingBuf
{
    uint32_t uiHead;
    uint32_t uiTail;
    uint32_t uiLen;
    uint32_t uiCount;
    void **ppvData;
} sRingBuf;

struct sRingBuf *psRingBufNew(uint32_t len)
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

    for (uint32_t ii = 0; ii < psRBuf->uiLen; ii++)
    {
        if (psRBuf->ppvData[ii])
        {
            free(psRBuf->ppvData[ii]);
        }
    }

    free(psRBuf->ppvData);
    free(psRBuf);
}

int32_t iRingBufPushFront(struct sRingBuf *psRBuf, void *pvIt)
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

int32_t iRingBufPushBack(struct sRingBuf *psRBuf, void *pvIt)
{
    uint32_t uiTryTail = psRBuf->uiTail ? psRBuf->uiTail - 1 : (psRBuf->uiLen - 1);
    if (psRBuf->ppvData[uiTryTail])
    {
        return -1;
    }

    psRBuf->uiCount++;
    psRBuf->ppvData[uiTryTail] = pvIt;
    psRBuf->uiTail = uiTryTail;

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
    uint32_t index = psRBuf->uiTail;

    for (uint32_t ii = 0;
         ii < psRBuf->uiCount;
         ii++)
    {
        func(psRBuf->ppvData[index]);
        index = (index + 1) % psRBuf->uiLen;
    }
}

void *pvRingBufPeek(struct sRingBuf *psRBuf, uint32_t offset)
{
    return psRBuf->ppvData[(psRBuf->uiTail + offset) % psRBuf->uiLen];
}

int32_t iRingBufSpaceLeft(struct sRingBuf *psRBuf)
{
    return psRBuf->uiLen - psRBuf->uiCount;
}

int32_t iRingBufItemsCount(struct sRingBuf *psRBuf)
{
    return psRBuf->uiCount;
}