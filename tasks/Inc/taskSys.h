#ifndef taskSys_H
#define taskSys_H
#include <stm32g4xx_hal_def.h>

typedef enum
{
    SYS_CMD_NONE = 0U,
    SYS_CMD_VOL_UP,
    SYS_CMD_VOL_DOWN,
    SYS_CMD_PAUSE_REPLAY,
} sysCmd_t;

HAL_StatusTypeDef systemTaskInit(void);
void systemTaskLoop(void);

#endif