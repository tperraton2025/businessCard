#ifndef HD_I2S_H
#define HD_I2S_H

#include <i2s.h>
#include <stdint.h>

int32_t HD_I2S_TransmitDMA(int16_t *data, uint32_t len);

void HD_I2S_TxCpltCallback(void);

#endif