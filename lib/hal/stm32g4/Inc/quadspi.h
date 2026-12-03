/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    quadspi.h
 * @brief   This file contains all the function prototypes for
 *          the quadspi.c file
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
#ifndef __QUADSPI_H__
#define __QUADSPI_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>

    /* USER CODE BEGIN Includes */

    /* USER CODE END Includes */

    extern QSPI_HandleTypeDef hqspi1;

    /* USER CODE BEGIN Private defines */
#define MX_QSPI_DELAY_IN_MS (100000U)
    /* USER CODE END Private defines */

    void MX_QUADSPI1_Init(void);
    void MX_QSPI_MspDeInit(void);
    /* USER CODE BEGIN Prototypes */

    int32_t MX_QSPI_IsReady(void);

    int32_t MX_QSPI_SetupRawBytes(uint32_t uiNbData);

    int32_t MX_QSPI_1LSetup(uint32_t uiCommand,
                            uint32_t uiAddress,
                            uint32_t uiAdrMode,
                            uint32_t uiNbData);
    int32_t MX_QSPI_4LSetup(uint32_t uiCommand,
                            uint32_t uiAddress,
                            uint32_t uiNbData,
                            uint32_t dummyCycles);

    int32_t MX_QSPI_Receive(const uint8_t *pucData);
    int32_t MX_QSPI_Transmit(const uint8_t *pucData);

    int32_t MX_QSPI_Receive_DMA(uint8_t *pucData);
    int32_t MX_QSPI_Transmit_DMA(const uint8_t *pucData);

    void HD_QSPI_TxCpltCallBack(void);
    void HD_QSPI_RxCpltCallBack(void);
    /* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __QUADSPI_H__ */
