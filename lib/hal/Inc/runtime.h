#ifndef RUN_TIME_H
#define RUN_TIME_H

unsigned int MX_TimMicroSec_Start(TIM_HandleTypeDef *tim_baseHandle);
unsigned int sStopWatchStop(TIM_HandleTypeDef *tim_baseHandle);

#define STOP_WATCH (1)

#if ((1) == STOP_WATCH)

typedef struct sRunTime
{
    unsigned int start;
    unsigned int stop;
    unsigned int total;
} sRunTime;

#define runtime_init() sRunTime runtime = {0}
#define runtime_start() MX_TimMicroSec_Start(&htim_MicroSecond)
#define runtime_stop() runtime.stop = sStopWatchStop(&htim_MicroSecond)
#define runtime_eval() runtime.total = runtime.stop - runtime.start;

#else
#define runtime_init()
#define runtime_start()
#define runtime_stop()
#define runtime_eval() 
#endif

#endif