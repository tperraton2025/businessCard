#ifndef TASK_MP3_H
#define TASK_MP3_H

typedef struct mp3TaskRunner *mp3TaskRunner_h;
extern mp3TaskRunner_h mp3TaskRunnerObj;

mp3TaskRunner_h mp3TaskInit(void);
void mp3TaskDecode(mp3TaskRunner_h runner, const uint8_t * mp3start, const uint8_t *mp3end);
void mp3TaskDest(mp3TaskRunner_h runner);
BaseType_t mp3SendCmd(uint16_t sysCmd);

#endif