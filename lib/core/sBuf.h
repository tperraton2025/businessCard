#ifndef S_BUF_H
#define S_BUF_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include <stdint.h>

    typedef struct sBuf *psBuf;

    struct sBuf *psBufNew(uint32_t size);

    void vBufFree(struct sBuf *buf);

    uint32_t *uiBufSize(struct sBuf *buf);
    uint32_t *uiBufLoad(struct sBuf *buf);
    uint8_t *pucBufData(struct sBuf *buf);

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

    psRingBuf psRingBufNew(uint32_t len);

    void vRingBufFree(struct sRingBuf *psRBuf);

    int32_t iRingBufPushFront(struct sRingBuf *psRBuf, void *pvIt);
    int32_t iRingBufPushBack(struct sRingBuf *psRBuf, void *pvIt);
    int32_t iRingBufSpaceLeft(struct sRingBuf *psRBuf);
    int32_t iRingBufItemsCount(struct sRingBuf *psRBuf);

    void *pvRingBufPopFirst(struct sRingBuf *psRBuf);
    void *pvRingBufPopLast(struct sRingBuf *psRBuf);
    void *pvRingBufPeek(struct sRingBuf *psRBuf, uint32_t offset);

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */
#endif