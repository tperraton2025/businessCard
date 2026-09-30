#include <HD_I2S.h>

int32_t HD_I2S_TransmitDMA(int16_t *data, uint32_t len)
{
    return MX_I2S_TransmitDMA((uint16_t *)data, len);
}

void MX_I2S_TxCpltCallback(void)
{
    HD_I2S_TxCpltCallback();
}