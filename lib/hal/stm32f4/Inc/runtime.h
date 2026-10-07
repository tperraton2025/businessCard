#ifndef RUN_TIME_H
#define RUN_TIME_H
#include <tim.h>

uint32_t MX_TimMicroSec_Start(TIM_HandleTypeDef *tim_baseHandle);
uint32_t sStopWatchStop(TIM_HandleTypeDef *tim_baseHandle);

#define STOP_WATCH (0)

#if ((1) == STOP_WATCH)

typedef struct sRunTime
{
    uint32_t start;
    uint32_t stop;
    uint32_t total;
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