#include <main.h>
#include <taskHelpers.h>

#include <taskGui.h>
#include <taskImu.h>

#include <ansi.h>
#include <lis3mdl/lis3mdl.h>
#include <stm32g4xx_hal_i2c.h>

#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

void imuLoop(void const *argument);
void runImuFree(psRun run);
int imuTaskId(psRun run);
int imuOutput(void *run);
void imuLoop(void const *argument);

const osThreadDef_t psThreadDefImu = {.name = "taskImu",
                                      .pthread = imuLoop,
                                      .tpriority = osPriorityRealtime,
                                      .instances = 0,
                                      .stacksize = 192};
static psRun runner;

typedef struct sAttrImu
{
    unsigned char regAdd;
    unsigned char devId;
    unsigned char statusAux;
    unsigned char status;
    short accXimu;
    short accYimu;
    short accZimu;
    unsigned char data[2];
} sAttrImu;

void runImuInit(void)
{
    HAL_I2C_Init(&hi2c1);

    runner = psRunNew(&psThreadDefImu, sizeof(sAttrImu));
    sAttrImu *atr = (sAttrImu *)pvRunAttr(runner);

    imuTaskId(runner);

    atr->data[0] = LIS3MDL_REG_CTRL_1;
    atr->data[1] = (0b0111 << 4) | 0b0111;
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, atr->data, 2, 1);

    atr->data[0] = LIS3MDL_REG_CTRL_4;
    atr->data[1] = (0b00001000);
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, atr->data, 2, 1);
}

void runImuFree(psRun run)
{
    HAL_I2C_DeInit(&hi2c1);
    vRunFree(run);
}

int imuTaskId(psRun run)
{
    sAttrImu *atr = (sAttrImu *)pvRunAttr(run);

    atr->regAdd = LIS3MDL_REG_WHO_AM_I;

    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, &atr->regAdd, 1, 1);

    return HAL_I2C_Master_Receive(&hi2c1, LIS3MDL_I2C_ADDR, &atr->devId, 1, 1);
}

/**                       "xacc 1234567"   */
#define IMU_OUT_X_STR_DEF "xacc        "
#define IMU_OUT_X_STR_FMT "xacc %+.5i"

static char imuOutpuStr[] = IMU_OUT_X_STR_DEF;

int imuOutput(void *run)
{
    osDelay(500);
    
    sAttrImu *atr = (sAttrImu *)pvRunAttr(run);

    atr->regAdd = (0x80 | LIS3MDL_REG_OUT_X_L);

    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, &atr->regAdd, 1, 1);
    HAL_I2C_Master_Receive(&hi2c1, LIS3MDL_I2C_ADDR, (unsigned char *)&atr->accXimu, 6, 1);

    assert(sizeof(imuOutpuStr) > sprintf(imuOutpuStr, IMU_OUT_X_STR_FMT, atr->accXimu));

    vLog(imuOutpuStr, eLOG_LEVEL_INFO, xTaskGetTickCount());


    return HAL_OK;
}

/**
 * @brief Function implementing the imuTask thread.
 * @param argument: Not used
 * @retval None
 */

void imuLoop(void const *argument)
{
    /* Infinite loop */
    for (;;)
    {
        imuOutput(runner);
    }

    // delete:
    //   imuTaskRunDest(imu);
}