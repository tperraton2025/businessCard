/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    gpio.h
 * @brief   This file contains all the function prototypes for
 *          the gpio.c file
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <gpio.h>
#include <stddef.h>
#include <stdint.h>

  /* USER CODE BEGIN Includes */

  /* USER CODE END Includes */

  /* USER CODE BEGIN Private defines */
  typedef struct sGpioDef *psGpioDef;
  typedef const struct sGpioDef *pcsGpioDef;
  /* USER CODE END Private defines */

  void MX_GPIO_Init(void);
  void MX_GPIO_DeInit(void);

  /* USER CODE BEGIN Prototypes */

  pcsGpioDef MX_Gpio_ByName(const char *const name);
  const char *MX_Gpio_Name(pcsGpioDef pcsGpioDef);

  int32_t MX_Gpio_Set(pcsGpioDef pcsGpioDef, int32_t i32_state);
  int32_t MX_Gpio_RegisterExti(pcsGpioDef pcsGpioDef);

  void MX_GPIO_EXTI_Callback(pcsGpioDef pcsGpioDef);
  void MX_Gpio_Init(pcsGpioDef def);
  /* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */
