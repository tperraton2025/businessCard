#ifndef taskSys_H
#define taskSys_H

typedef enum
{
    SYS_CMD_NONE = 0U,
    SYS_CMD_VOL_UP,
    SYS_CMD_VOL_DOWN,
    SYS_CMD_PAUSE_REPLAY,
} sysCmd_t;

void sysTask_Init(void); 

#endif