/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    gpio.c
 * @brief   This file provides code for the configuration
 *          of all used GPIO pins.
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
#include <main.h>

#include <stdint.h>
#include <gpio.h>

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

typedef struct sGpioDef
{
  void *PORT;
  uint16_t PIN;
  const char *pccName;
} sGpioDef;

static sGpioDef sGpioDefs[] = {{.pccName = "set",
                                .PIN = TOUCH_SET_Pin,
                                .PORT = TOUCH_SET_GPIO_Port},
                               {.pccName = "up",
                                .PIN = TOUCH_UP_Pin,
                                .PORT = TOUCH_UP_GPIO_Port},
                               {.pccName = "down",
                                .PIN = TOUCH_DOWN_Pin,
                                .PORT = TOUCH_DOWN_GPIO_Port}};

/* USER CODE END 1 */

/** Configure pins as
 * Analog
 * Input
 * Output
 * EVENT_OUT
 * EXTI
 */
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4 | SPI_FLASH_CS_Pin | FLASH_WP_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, SPI1_DISP_DC_Pin | SPI1_DISP_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, DISP_NRST_Pin | GPIO_PIN_8, GPIO_PIN_RESET);

  /*Configure GPIO pins : TOUCH_SET_Pin TOUCH_UP_Pin TOUCH_DOWN_Pin */
  GPIO_InitStruct.Pin = TOUCH_SET_Pin | TOUCH_UP_Pin | TOUCH_DOWN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA4 SPI_FLASH_CS_Pin FLASH_WP_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_4 | SPI_FLASH_CS_Pin | FLASH_WP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : IMU_ALERT0_Pin */
  GPIO_InitStruct.Pin = IMU_ALERT0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(IMU_ALERT0_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : IMU_ALERT1_Pin */
  GPIO_InitStruct.Pin = IMU_ALERT1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(IMU_ALERT1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : SPI1_DISP_DC_Pin */
  GPIO_InitStruct.Pin = SPI1_DISP_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI1_DISP_DC_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : SPI1_DISP_CS_Pin */
  GPIO_InitStruct.Pin = SPI1_DISP_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SPI1_DISP_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : DISP_NRST_Pin */
  GPIO_InitStruct.Pin = DISP_NRST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DISP_NRST_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* USER CODE BEGIN 2 */
const char *gpioNameGet(GPIO_TypeDef *port, uint16_t pin)
{
  for (uint32_t index = 0; index < sizeof(sGpioDefs) / sizeof(sGpioDefs[0]); index++)
  {
    if (sGpioDefs[index].PORT == port && sGpioDefs[index].PIN == pin)
    {
      return sGpioDefs[index].pccName;
    }
  }
  assert_failed((uint8_t *)__FILE__, __LINE__);
  return NULL;
}
/* USER CODE END 2 */
