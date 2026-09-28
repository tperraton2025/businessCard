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

    /* USER CODE BEGIN Includes */

    /* USER CODE END Includes */

    extern QSPI_HandleTypeDef hqspi1;

    /* USER CODE BEGIN Private defines */

    /* USER CODE END Private defines */

    void MX_QUADSPI1_Init(void);
    void MX_QSPI_MspDeInit(void);

    /* USER CODE BEGIN Prototypes */
    int MX_QSPI_Command(unsigned int uiNbData,
                        unsigned int timeout);

    int MX_QSPI_1LSetup(unsigned int uiCommand,
                        unsigned int uiAddress,
                        unsigned int uiAdrMode,
                        unsigned int uiNbData,
                        unsigned int timeout);
    int MX_QSPI_4LSetup(unsigned int uiCommand,
                        unsigned int uiAddress,
                        unsigned int uiNbData,
                        unsigned int timeout);

    int MX_QSPI_Receive(unsigned int address,
                        unsigned char *pucData,
                        unsigned int timeout);
    int MX_QSPI_Rx_noAdress(unsigned int address,
                            unsigned char *pucData,
                            unsigned int timeout);
    int MX_QSPI_Receive_DMA(unsigned int address,
                            unsigned char *pucData);

    int MX_QSPI_Transmit(unsigned char *pucData,
                         unsigned int timeout);
    int MX_QSPI_Transmit_DMA(unsigned int address,
                             unsigned char *pucData);

    void HD_QSPI_TxCpltCallBack(void);
    void HD_QSPI_RxCpltCallBack(void);
    /* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __QUADSPI_H__ */
