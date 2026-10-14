/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    spi.c
 * @brief   This file provides code for the configuration
 *          of the SPI instances.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "spi.h"
#include <core_assert.h>
#include <core_util.h>
#include <string.h>
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

SPI_HandleTypeDef hspi_lcd;
DMA_HandleTypeDef hdma_spi1_tx;

typedef struct sSpi
{
  const char *name;
  SPI_HandleTypeDef *pSpi;
} sSpi;

sSpi pSpiArr[] = {{.name = "SPI1", .pSpi = &hspi_lcd}};

/* SPI1 init function */
void MX_SPI_Init(struct sSpi *hspi)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  hspi->pSpi->Instance = SPI1;
  hspi->pSpi->Init.Mode = SPI_MODE_MASTER;
  hspi->pSpi->Init.Direction = SPI_DIRECTION_1LINE;
  hspi->pSpi->Init.DataSize = SPI_DATASIZE_8BIT;
  hspi->pSpi->Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi->pSpi->Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi->pSpi->Init.NSS = SPI_NSS_SOFT;
  hspi->pSpi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi->pSpi->Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi->pSpi->Init.TIMode = SPI_TIMODE_DISABLE;

  hspi->pSpi->Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;

  if (HAL_SPI_Init(hspi->pSpi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *spiHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (spiHandle->Instance == SPI1)
  {
    /* USER CODE BEGIN SPI1_MspInit 0 */

    /* USER CODE END SPI1_MspInit 0 */
    /* SPI1 clock enable */
    __HAL_RCC_SPI1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**SPI1 GPIO Configuration
    PB3     ------> SPI1_SCK
    PB5     ------> SPI1_MOSI
    */
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* SPI1 DMA Init */
    /* SPI1_TX Init */
    hdma_spi1_tx.Instance = DMA1_Channel2;
    hdma_spi1_tx.Init.Request = DMA_REQUEST_SPI1_TX;
    hdma_spi1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_spi1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi1_tx.Init.Mode = DMA_NORMAL;
    hdma_spi1_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
    if (HAL_DMA_Init(&hdma_spi1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(spiHandle, hdmatx, hdma_spi1_tx);

    /* USER CODE BEGIN SPI1_MspInit 1 */

    /* USER CODE END SPI1_MspInit 1 */
  }
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef *spiHandle)
{

  if (spiHandle->Instance == SPI1)
  {
    /* USER CODE BEGIN SPI1_MspDeInit 0 */

    /* USER CODE END SPI1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI1_CLK_DISABLE();

    /**SPI1 GPIO Configuration
    PB3     ------> SPI1_SCK
    PB5     ------> SPI1_MOSI
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_3 | GPIO_PIN_5);

    /* SPI1 DMA DeInit */
    HAL_DMA_DeInit(spiHandle->hdmatx);
    /* USER CODE BEGIN SPI1_MspDeInit 1 */

    /* USER CODE END SPI1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
struct sSpi *MX_SPI_ByName(const char *const pcSpiName)
{
  struct sSpi *ret = NULL;
  for (size_t ii = 0U;
       ii < ARRAY_DIM(pSpiArr);
       ii++)
  {
    if (!strcmp(pSpiArr[ii].name, pcSpiName))
    {
      ret = &pSpiArr[ii];
      break;
    }
  }
  return ret;
}

int32_t MX_SPI_Transmit_DMA(psSPi pDev,
                            const uint8_t *pu8_data,
                            size_t u32_size)
{
  assert(pDev);
  assert(u32_size);
  assert(pu8_data);
  return HAL_SPI_Transmit_DMA(pDev->pSpi, pu8_data, u32_size);
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
  MX_SPI_TxCpltCallback(hspi);
}

int32_t MX_SPI_Busy(psSPi pDev)
{
  return HAL_SPI_STATE_READY != HAL_SPI_GetState(pDev->pSpi);
}
/* USER CODE END 1 */
