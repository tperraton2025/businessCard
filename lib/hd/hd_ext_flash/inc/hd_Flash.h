#ifndef HD_FLASH_H
#define HD_FLASH_H
#include <stdint.h>

typedef enum
{
    EXT_FLASH_STATUS_OK = 0U,
    EXT_FLASH_STATUS_WAIT,
    EXT_FLASH_STATUS_ERROR,
    EXT_FLASH_STATUS_PARAM,
    EXT_FLASH_STATUS_MAX
} eHD_FlashStatus;

eHD_FlashStatus HD_FlashReset(void);
eHD_FlashStatus HD_FlashIdentify(void);
eHD_FlashStatus HD_FlashGetStatus(unsigned short *status);

eHD_FlashStatus HD_FlashSetStatus(unsigned short status);
eHD_FlashStatus HD_FlashResetStatus(unsigned short status);

eHD_FlashStatus HD_FlashRead(unsigned int addr,
                             unsigned char *data,
                             unsigned int len);
eHD_FlashStatus HD_FlashWrite(unsigned int addr,
                              const unsigned char *data,
                              unsigned int len);

eHD_FlashStatus HD_FlashWriteEnabled(void);

eHD_FlashStatus HD_FlashEnable_QE(void);
eHD_FlashStatus HD_FlashEnable_WP(void);
eHD_FlashStatus HD_FlashDisable_WP(void);
eHD_FlashStatus HD_FlashWrite(unsigned int addr,
                              const unsigned char *data,
                              unsigned int len);
eHD_FlashStatus HD_FlashRead(unsigned int addr,
                             unsigned char *data,
                             unsigned int len);
eHD_FlashStatus HD_FlashTestGet(unsigned char *data,
                                unsigned int len);
eHD_FlashStatus HD_FlashWriteInProgress(void);
#endif