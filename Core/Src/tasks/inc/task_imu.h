#ifndef TASK_IMU_H
#define TASK_IMU_H

typedef struct imuTaskRunner *imuTaskRunner_h; 

imuTaskRunner_h imuTaskInit(void);

HAL_StatusTypeDef imuTaskId(imuTaskRunner_h runner);
HAL_StatusTypeDef imuTaskRecovery(imuTaskRunner_h runner);
HAL_StatusTypeDef imuTaskOutput(imuTaskRunner_h runner);
void imuTaskDest(imuTaskRunner_h runner);

uint8_t imuTaskStatus(imuTaskRunner_h runner);

#endif