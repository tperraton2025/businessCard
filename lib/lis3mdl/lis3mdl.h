#ifndef LIS3MDL_H
#define LIS3MDL_H

#define LIS3MDL_I2C_ADDR (0b0011001 << 1)
#define LIS3MDL_DEV_ID ((unsigned char)0b00110011)

/** Read-only registers */
#define LIS3MDL_REG_STATUS_AUX (0x07)
#define LIS3MDL_REG_OUT_ADC1_L (0x08)
#define LIS3MDL_REG_OUT_ADC1_H (0x09)
#define LIS3MDL_REG_OUT_ADC2_L (0x0A)
#define LIS3MDL_REG_OUT_ADC2_H (0x0B)
#define LIS3MDL_REG_OUT_ADC3_L (0x0C)
#define LIS3MDL_REG_OUT_ADC3_H (0x0D)
#define LIS3MDL_REG_STATUS (0x27)
#define LIS3MDL_REG_OUT_X_L (0x28)
#define LIS3MDL_REG_OUT_X_H (0x29)
#define LIS3MDL_REG_OUT_Y_L (0x2A)
#define LIS3MDL_REG_OUT_Y_H (0x2B)
#define LIS3MDL_REG_OUT_Z_L (0x2C)
#define LIS3MDL_REG_OUT_Z_H (0x2D)
#define LIS3MDL_REG_FIFO_SRC (0x2F)
#define LIS3MDL_REG_INT1_THS (0x32)
#define LIS3MDL_REG_INT2_THS (0x36)
#define LIS3MDL_REG_CLICK_THS (0x3A)
#define LIS3MDL_REG_TIME_LIMIT (0x3B)
#define LIS3MDL_REG_TIME_LATENCY (0x3C)
#define LIS3MDL_REG_TIME_WINDOW (0x3D)
#define LIS3MDL_REG_ACT_THS (0x3E)
#define LIS3MDL_REG_ACT_DUR (0x3F)
#define LIS3MDL_REG_WHO_AM_I (0x0F)
#define LIS3MDL_REG_INT1_SRC (0x31)
#define LIS3MDL_REG_INT2_SRC (0x35)
#define LIS3MDL_REG_CLICK_SRC (0x39)

/** Read-write registers */
#define LIS3MDL_REG_CTRL_0 (0x1E)
#define LIS3MDL_REG_TEMP_CFG (0x1F)
#define LIS3MDL_REG_CTRL_1 (0x20)
#define LIS3MDL_REG_CTRL_2 (0x21)
#define LIS3MDL_REG_CTRL_3 (0x22)
#define LIS3MDL_REG_CTRL_4 (0x23)
#define LIS3MDL_REG_CTRL_5 (0x24)
#define LIS3MDL_REG_CTRL_6 (0x25)
#define LIS3MDL_REG_REFERENCE (0x26)
#define LIS3MDL_REG_FIFO_CTRL (0x2E)
#define LIS3MDL_REG_INT1_CFG (0x30)
#define LIS3MDL_REG_INT1_DURATION (0x33)
#define LIS3MDL_REG_INT2_CFG (0x34)
#define LIS3MDL_REG_INT2_DURATION (0x37)
#define LIS3MDL_REG_CLICK_CFG (0x38)

#define IS_RW_REG(addr) (LIS3MDL_REG_STATUS_AUX == addr || LIS3MDL_REG_OUT_ADC1_L == addr ||           \
                         LIS3MDL_REG_OUT_ADC1_H == addr || LIS3MDL_REG_OUT_ADC2_L == addr ||   \
                         LIS3MDL_REG_OUT_ADC2_H == addr || LIS3MDL_REG_OUT_ADC3_L == addr ||   \
                         LIS3MDL_REG_OUT_ADC3_H == addr || LIS3MDL_REG_STATUS == addr ||   \
                         LIS3MDL_REG_OUT_X_L == addr || LIS3MDL_REG_OUT_X_H == addr ||         \
                         LIS3MDL_REG_OUT_Y_L == addr || LIS3MDL_REG_OUT_Y_H == addr ||         \
                         LIS3MDL_REG_OUT_Z_L == addr || LIS3MDL_REG_OUT_Z_H == addr ||         \
                         LIS3MDL_REG_FIFO_SRC == addr || LIS3MDL_REG_INT1_THS == addr ||   \
                         LIS3MDL_REG_INT2_THS == addr || LIS3MDL_REG_CLICK_THS == addr ||      \
                         LIS3MDL_REG_TIME_LIMIT == addr || LIS3MDL_REG_TIME_LATENCY == addr || \
                         LIS3MDL_REG_TIME_WINDOW == addr || LIS3MDL_REG_ACT_THS == addr ||     \
                         LIS3MDL_REG_ACT_DUR == addr || LIS3MDL_REG_WHO_AM_I == addr ||        \
                         LIS3MDL_REG_INT1_SRC == addr || LIS3MDL_REG_INT2_SRC == addr ||       \
                         LIS3MDL_REG_CLICK_SRC == addr)

#define IS_RO_REG(addr) (LIS3MDL_REG_CTRL_0 == addr || LIS3MDL_REG_TEMP_CFG == addr ||  \
                         LIS3MDL_REG_CTRL_1 == addr || LIS3MDL_REG_CTRL_2 == addr ||     \
                         LIS3MDL_REG_CTRL_3 == addr || LIS3MDL_REG_CTRL_4 == addr ||     \
                         LIS3MDL_REG_CTRL_5 == addr || LIS3MDL_REG_CTRL_6 == addr ||     \
                         LIS3MDL_REG_REFERENCE == addr || LIS3MDL_REG_FIFO_CTRL == addr || \
                         LIS3MDL_REG_INT1_CFG == addr || LIS3MDL_REG_INT1_DURATION == addr ||  \
                         LIS3MDL_REG_INT2_CFG == addr || LIS3MDL_REG_INT2_DURATION == addr ||  \
                         LIS3MDL_REG_CLICK_CFG == addr)
#endif