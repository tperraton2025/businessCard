#ifndef S_BUF_H
#define S_BUF_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    typedef struct sBuf *psBuf;

    struct sBuf *psBufNew(unsigned int size);

    void vBufFree(struct sBuf *buf);

    unsigned int *uiBufSize(struct sBuf *buf);
    unsigned int *uiBufLoad(struct sBuf *buf);
    unsigned char *pucBufData(struct sBuf *buf);

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

/**
 * @class Ring-buffer class;
 *
 */

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    typedef struct sRingBuf *psRingBuf;

    psRingBuf psRingBufNew(unsigned int len);

    void vRingBufFree(struct sRingBuf *psRBuf);

    int iRingBufPushFront(struct sRingBuf *psRBuf, void *pvIt);
    int iRingBufPushBack(struct sRingBuf *psRBuf, void *pvIt);
    int iRingBufSpaceLeft(struct sRingBuf *psRBuf);
    int iRingBufItemsCount(struct sRingBuf *psRBuf);

    void *pvRingBufPopFirst(struct sRingBuf *psRBuf);
    void *pvRingBufPopLast(struct sRingBuf *psRBuf);
    void *pvRingBufPeek(struct sRingBuf *psRBuf, unsigned int offset);

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif