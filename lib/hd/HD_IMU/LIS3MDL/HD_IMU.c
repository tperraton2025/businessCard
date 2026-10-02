#include <HD_IMU.h>
#include <i2c.h>
#include <lis3mdl.h>
#include <stdint.h>

static uint8_t pu8_ImuData[8];

int32_t HD_IMU_Init(void)
{
    MX_I2C1_Init();

    pu8_ImuData[0] = LIS3MDL_REG_CTRL_1;
    pu8_ImuData[1] = (0b0111 << 4) | 0b0111;
    MX_I2C_Master_Transmit(LIS3MDL_I2C_ADDR, pu8_ImuData, 2);

    pu8_ImuData[0] = LIS3MDL_REG_CTRL_4;
    pu8_ImuData[1] = (0b00001000);
    MX_I2C_Master_Transmit(LIS3MDL_I2C_ADDR, pu8_ImuData, 2);

    return 0;
}

int32_t HD_IMU_DeInit(void)
{
    HAL_I2C_DeInit(&hi2c1);

    return 0;
}

int32_t HD_IMU_Identify(void)
{

    pu8_ImuData[0] = LIS3MDL_REG_WHO_AM_I;

    MX_I2C_Master_Transmit(LIS3MDL_I2C_ADDR, &pu8_ImuData[0], 1);

    MX_I2C_Master_Receive(LIS3MDL_I2C_ADDR, &pu8_ImuData[0], 1);

    return LIS3MDL_DEV_ID == pu8_ImuData[0];
}

//TODO: fix all 0 output when mp3 plays
int32_t HD_IMU_Read_Outputs(sHD_IMU_OutPut *out)
{
    pu8_ImuData[0] = (0x80 | LIS3MDL_REG_OUT_X_L);

    MX_I2C_Master_Transmit(LIS3MDL_I2C_ADDR, &pu8_ImuData[0], 1);

    MX_I2C_Master_Receive(LIS3MDL_I2C_ADDR, (uint8_t *)&out->i16accXimu, 6);
    MX_I2C_Master_Receive(LIS3MDL_I2C_ADDR, (uint8_t *)&out->i16accXimu, 6);
    MX_I2C_Master_Receive(LIS3MDL_I2C_ADDR, (uint8_t *)&out->i16accXimu, 6);

    return 0;
}
