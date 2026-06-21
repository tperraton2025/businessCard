#ifndef task_sys_H
#define task_sys_H


typedef enum 
{
    SYS_CMD_NONE = 0U,
    SYS_CMD_VOL_UP,
    SYS_CMD_VOL_DOWN,
    SYS_CMD_PAUSE_REPLAY,
}sysCmd_t;


HAL_StatusTypeDef systemTaskInit(void);
void systemTaskLoop(void);

#endif