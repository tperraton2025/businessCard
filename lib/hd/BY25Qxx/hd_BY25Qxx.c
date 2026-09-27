#include "hd_BY25Qxx.h"
#include <core_util.h>

#define BY25XX_BUFFER_LEN (256)

extern SPI_HandleTypeDef hspi3;

typedef struct BY25xx_Handle
{
    struct cs_gpio
    {
        GPIO_TypeDef *PORT;
        unsigned short Pin;
    } hgpio;
    SPI_HandleTypeDef *hspi;
} BY25xx_Handle_t;

static BY25xx_Handle_t by25xx_handle = {.hspi = &hspi3, .hgpio = {.Pin = SPI_FLASH_CS_Pin, .PORT = SPI_FLASH_CS_GPIO_Port}};
BY25xx_Handle_h BY25xx_h = &by25xx_handle;

static unsigned char spi1_tx_data[BY25XX_BUFFER_LEN] = {0};
static unsigned char spi1_rx_data[BY25XX_BUFFER_LEN] = {0};

static HAL_BY25xx_STATUS by25qxxWriteCommand(BY25xx_Handle_h flash_h, HAL_BY25Qxx_cmds cmd)
{
    HAL_BY25xx_STATUS ret = BY25_STATUS_OK;

    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_RESET);
    spi1_tx_data[0] = BY25_CMD_WR_EN;
    ret = HAL_SPI_Transmit(flash_h->hspi, spi1_tx_data, 1U, 500);
    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_SET);
    return ret;
}

int by25qxxIsBusy(BY25xx_Handle_h flash_h)
{
    int status = by25qxxReadStatus(flash_h);
    return status & (1 << BY25_FLAG_WIP);
}

int by25qxxIdentify(BY25xx_Handle_h flash_h)
{
    int ret = HAL_OK;

    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_RESET);

    spi1_tx_data[0] = BY25_CMD_RD_ID;
    ret = HAL_SPI_TransmitReceive(flash_h->hspi, spi1_tx_data, spi1_rx_data, 6U, 500);
    if (ret)
    {
        goto exit;
    }

exit:
    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_SET);

    unsigned char deviceId = spi1_rx_data[5];
    unsigned char manufacturerId = spi1_rx_data[4];

    return ((manufacturerId != BY25_ID_MANUFACTURER) || (deviceId != BY25_ID_DEVICE));
}

int by25qxxReadStatus(BY25xx_Handle_h flash_h)
{
    int ret = HAL_OK;

    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_RESET);

    spi1_tx_data[0] = BY25_CMD_RD_STAT_1;
    ret = HAL_SPI_TransmitReceive(flash_h->hspi, spi1_tx_data, spi1_rx_data, 4U, 500);
    if (ret)
    {
        goto exit;
    }

exit:
    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_SET);

    int deviceStatus = 0U;
    deviceStatus |= spi1_rx_data[1] << 16;
    deviceStatus |= spi1_rx_data[2] << 8;
    deviceStatus |= spi1_rx_data[3];

    return deviceStatus;
}

int by25qxxRead(BY25xx_Handle_h flash_h, unsigned int addr, size_t len, unsigned char *data)
{
    int ret = HAL_OK;
 
    assert(data != NULL);

    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_RESET);

    spi1_tx_data[0] = BY25_CMD_READ_NORMAL;
    spi1_tx_data[1] = (addr >> 16) & 0xff;
    spi1_tx_data[2] = (addr >> 8) & 0xff;
    spi1_tx_data[3] = (addr) & 0xff;

    ret = HAL_SPI_TransmitReceive(flash_h->hspi, spi1_tx_data, data, len + 4, 500);

    if (ret)
    {
        goto exit;
    }

exit:
    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_SET);
    return ret;
}

int by25qxxWrite(BY25xx_Handle_h flash_h, unsigned int addr, size_t len, unsigned char *data)
{
    int ret = HAL_OK;
    assert(len < ARRAY_DIM(spi1_tx_data));
    assert(data != NULL);

    by25qxxWriteCommand(flash_h, BY25_CMD_WR_EN);
    size_t attempts = 65535;

    while (
        attempts &&
        (0U == (by25qxxReadStatus(flash_h) & (1 << BY25_FLAG_WEL))))
    {
        attempts--;
    }

    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_RESET);

    spi1_tx_data[0] = BY25_CMD_PAGE_PROGRAM;
    spi1_tx_data[1] = (addr >> 16) & 0xff;
    spi1_tx_data[2] = (addr >> 8) & 0xff;
    spi1_tx_data[3] = (addr) & 0xff;
    memcpy(spi1_tx_data + 3, data, len);
    ret = HAL_SPI_Transmit(flash_h->hspi, spi1_tx_data, 4U + len, 500);
    if (ret)
    {
        goto exit;
    }

exit:
    HAL_GPIO_WritePin(flash_h->hgpio.PORT, flash_h->hgpio.Pin, GPIO_PIN_SET);
    return ret;
}
