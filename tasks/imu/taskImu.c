#include <task_helpers.h>
#include <main.h>

#include <HD_IMU.h>
#include <taskGui.h>
#include <taskImu.h>

#include <ansi.h>
#include <core_assert.h>

#include <stdio.h>
#include <string.h>

typedef struct sAttrImu
{
    sHD_IMU_OutPut out;
} sAttrImu;

static void imuLoop(void const *argument);

const osThreadDef_t ps_threadDefImu = {.name = "taskImu",
                                      .pthread = imuLoop,
                                      .tpriority = osPriorityLow,
                                      .instances = 0,
                                      .stacksize = 128};
static psRun runner;

void imuTask_Init(void)
{
    runner = psRunNew(&ps_threadDefImu, sizeof(sAttrImu));

    HD_IMU_Identify();
    HD_IMU_Init();
}

void runImuFree(psRun run)
{
    HD_IMU_DeInit();
    vRunnerFree(run);
}

/**                       "xacc 1234567"   */
#define IMU_OUT_X_STR_DEF "xacc        "
#define IMU_OUT_X_STR_FMT "xacc %+.5i"

static char imuOutpuStr[] = IMU_OUT_X_STR_DEF;

int32_t imuOutput(void *run)
{
    osDelay(1000);

    sAttrImu *atr = (sAttrImu *)pv_attr(run);

    HD_IMU_Read_Outputs(&atr->out);

    assert(sizeof(imuOutpuStr) > sprintf(imuOutpuStr, IMU_OUT_X_STR_FMT, atr->out.i16accXimu));

    vLog(imuOutpuStr, eLOG_LEVEL_INFO, 0);

    return HAL_OK;
}

/**
 * @brief Function implementing the imuTask thread.
 * @param argument: Not used
 * @retval None
 */

static void imuLoop(void const *argument)
{
    /* Infinite loop */
    for (;;)
    {
        imuOutput(runner);
    }

    // delete:
    //   imuTaskRunDest(imu);
}