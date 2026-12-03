/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.h
 * @brief          : Header for main.c file.
 *                   This file contains the common defines of the application.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

  /* Private includes ----------------------------------------------------------*/
  /* USER CODE BEGIN Includes */
  /* USER CODE END Includes */

  
  /* Exported types ------------------------------------------------------------*/
  /* USER CODE BEGIN ET */
  /* USER CODE END ET */
  
  /* Exported constants --------------------------------------------------------*/
  /* USER CODE BEGIN EC */
  
  /* USER CODE END EC */
  
  /* Exported macro ------------------------------------------------------------*/
  /* USER CODE BEGIN EM */
  /* USER CODE END EM */

  /* Exported functions prototypes ---------------------------------------------*/
  void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TOUCH_SET_Pin GPIO_PIN_13
#define TOUCH_SET_GPIO_Port GPIOC
#define TOUCH_SET_EXTI_IRQn EXTI15_10_IRQn
#define TOUCH_UP_Pin GPIO_PIN_14
#define TOUCH_UP_GPIO_Port GPIOC
#define TOUCH_UP_EXTI_IRQn EXTI15_10_IRQn
#define TOUCH_DOWN_Pin GPIO_PIN_15
#define TOUCH_DOWN_GPIO_Port GPIOC
#define TOUCH_DOWN_EXTI_IRQn EXTI15_10_IRQn
#define IMU_ALERT0_Pin GPIO_PIN_6
#define IMU_ALERT0_GPIO_Port GPIOC
#define SPI_FLASH_CS_Pin GPIO_PIN_8
#define SPI_FLASH_CS_GPIO_Port GPIOA
#define FLASH_WP_Pin GPIO_PIN_9
#define FLASH_WP_GPIO_Port GPIOA
#define IMU_ALERT1_Pin GPIO_PIN_10
#define IMU_ALERT1_GPIO_Port GPIOA
#define SPI1_DISP_DC_Pin GPIO_PIN_10
#define SPI1_DISP_DC_GPIO_Port GPIOC
#define SPI1_DISP_CS_Pin GPIO_PIN_11
#define SPI1_DISP_CS_GPIO_Port GPIOC
#define DISP_NRST_Pin GPIO_PIN_6
#define DISP_NRST_GPIO_Port GPIOB
#define SPI_FLASH_WP_Pin GPIO_PIN_7
#define SPI_FLASH_WP_GPIO_Port GPIOA
#define SPI_FLASH_IO2_Pin GPIO_PIN_7
#define SPI_FLASH_IO2_GPIO_Port GPIOA

  /* USER CODE BEGIN Private defines */

  /* ARRAY HANDLING HELPERS*/
  /* END ARRAY HANDLING HELPERS*/

  /* CMSIS OS HELPERS*/

  /* END CMSIS OS HELPERS*/

  /* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
