#ifndef TASK_MP3_CONV_H
#define TASK_MP3_CONV_H

void mp3Task_Init(void);

BaseType_t i32TaskMp3_SendCmd(unsigned short sysCmd);
void vMp3task_fopen(const char *fname);

#endif