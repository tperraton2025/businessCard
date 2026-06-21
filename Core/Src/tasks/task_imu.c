#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "main.h"
#include "task_imu.h"
#include "task.h"

#include "lis3mdl/lis3mdl.h"

#include <helpers.h>
#include <string.h>
#include <stm32g4xx_hal_i2c.h>

extern I2C_HandleTypeDef hi2c1;

typedef struct imuTaskRunner
{
    uint8_t regAdd;
    uint8_t devId;
    uint8_t statusAux;
    uint8_t status;
    int16_t accXimu;
    int16_t accYimu;
    int16_t accZimu;
} imuTaskRunner_t;

imuTaskRunner_h imuTaskInit(void)
{
    HAL_I2C_Init(&hi2c1);

    imuTaskRunner_h runner = NULL;

    runner = pvPortMalloc(sizeof(imuTaskRunner_t));
    memset(runner, 0, sizeof(imuTaskRunner_t));

    if (!runner)
        goto fail;

    imuTaskId(runner);
    if (LIS3MDL_DEV_ID != runner->devId)
        goto fail;

    uint8_t reg1data[2] = {LIS3MDL_REG_CTRL_1, (0b0111 << 4) | 0b0111};
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, reg1data, 2, 1);

    reg1data[0] = LIS3MDL_REG_CTRL_4;
    reg1data[1] = (0b00001000);
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, reg1data, 2, 1);

    goto success;

fail:
    if (runner)
        v_h_free(runner);
success:
    return runner;
}

void imuTaskDest(imuTaskRunner_h runner)
{
    HAL_I2C_DeInit(&hi2c1);
    v_h_free(runner);
}

HAL_StatusTypeDef imuTaskId(imuTaskRunner_h runner)
{
    runner->regAdd = LIS3MDL_REG_WHO_AM_I;
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, &runner->regAdd, 1, 1);
    return HAL_I2C_Master_Receive(&hi2c1, LIS3MDL_I2C_ADDR, &runner->devId, 1, 1);
}

HAL_StatusTypeDef imuTaskOutput(imuTaskRunner_h runner)
{
    runner->regAdd = (0x80 | LIS3MDL_REG_OUT_X_L);
    HAL_I2C_Master_Transmit(&hi2c1, LIS3MDL_I2C_ADDR, &runner->regAdd, 1, 1);
    return HAL_I2C_Master_Receive(&hi2c1, LIS3MDL_I2C_ADDR, (uint8_t *)&runner->accXimu, 6, 1);
}

uint8_t imuTaskGetError(imuTaskRunner_h runner)
{
    return runner->status;
}

HAL_StatusTypeDef imuTaskRecovery(imuTaskRunner_h runner)
{
    HAL_I2C_GetError(&hi2c1);
    return HAL_I2C_Init(&hi2c1);
}

uint8_t imuTaskStatus(imuTaskRunner_h runner)
{
    return runner->status;
}