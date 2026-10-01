#ifndef HD_IMU_H
#define HD_IMU_H

#include <stdint.h>

typedef struct
{
    int16_t i16accXimu;
    int16_t i16accYimu;
    int16_t i16accZimu;
} sHD_IMU_OutPut;

int32_t HD_IMU_Init(void);
int32_t HD_IMU_DeInit(void);
int32_t HD_IMU_Identify(void);
int32_t HD_IMU_Read_Outputs(sHD_IMU_OutPut *out);

#endif