#ifndef TASK_MP3_CONV_H
#define TASK_MP3_CONV_H

typedef struct mp3TaskRunner *mp3TaskRunner_h;
extern mp3TaskRunner_h mp3TaskRunnerObj;

mp3TaskRunner_h mp3TaskInit(void);
void mp3TaskDecode(mp3TaskRunner_h runner, const unsigned char *mp3start, const unsigned char *mp3end);
void mp3TaskDest(mp3TaskRunner_h runner);
BaseType_t mp3SendCmd(unsigned short sysCmd);

#endif