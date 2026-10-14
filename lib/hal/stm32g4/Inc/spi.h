/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    spi.h
 * @brief   This file contains all the function prototypes for
 *          the spi.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>

  /* USER CODE BEGIN Includes */
  typedef struct sSpi *psSPi;
  /* USER CODE END Includes */

  /* USER CODE BEGIN Private defines */

  /* USER CODE END Private defines */

  void MX_SPI_Init(psSPi pspi);
  void MX_SPI_GetState(psSPi pspi);
  struct sSpi *MX_SPI_ByName(const char *const pcSpiName);

  /* USER CODE BEGIN Prototypes */
  int32_t MX_SPI_Busy(psSPi pDev);
  int32_t MX_SPI_Transmit_DMA(psSPi pDev,
                              const uint8_t *pu8_data,
                              size_t u32_size);
  void MX_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi);
  /* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __SPI_H__ */
