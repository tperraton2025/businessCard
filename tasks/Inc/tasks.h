#ifndef TASKS_H
#define TASKS_H

#include <taskGui.h>
#include <taskSys.h>
#include <task_Logger.h>
#include <task_ExtFlash.h>

#ifdef ENABLE_IMU
#include <taskImu.h>
#endif
#ifdef ENABLE_FLASH
#include <task_ExtFlash.h>
#endif
#ifdef ENABLE_I2S
#include <task_i2s.h>
#endif
#ifdef ENABLE_MP3
#include <task_Mp3.h>
#endif
typedef enum
{
    eTASK_INFO,
    eTASK_ALERT,
} eTaslkMesg;
#endif