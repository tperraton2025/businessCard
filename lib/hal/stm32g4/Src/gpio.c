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

#include <core_assert.h>
#include <core_util.h>
#include <gpio.h>

#include <stdint.h>
#include <string.h>

/* USER CODE BEGIN 0 */
typedef struct sGpioDef
{
  GPIO_InitTypeDef conf;
  GPIO_TypeDef *port;

  const char *name;
} sGpioDef;
/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

static const sGpioDef *psExtiArr[16];
static const sGpioDef xStartGpioDefs[] = {
    {.name = "capacitive touch set",
     .port = TOUCH_SET_GPIO_Port,
     .conf = {.Pin = TOUCH_SET_Pin,
              .Mode = GPIO_MODE_IT_FALLING,
              .Pull = GPIO_PULLUP,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "capacitive touch up",
     .port = TOUCH_UP_GPIO_Port,
     .conf = {.Pin = TOUCH_UP_Pin,
              .Mode = GPIO_MODE_IT_FALLING,
              .Pull = GPIO_PULLUP,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "capacitive touch down",
     .port = TOUCH_DOWN_GPIO_Port,
     .conf = {.Pin = TOUCH_DOWN_Pin,
              .Mode = GPIO_MODE_IT_FALLING,
              .Pull = GPIO_PULLUP,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "IMU alert 0",
     .port = IMU_ALERT0_GPIO_Port,
     .conf = {.Pin = IMU_ALERT0_Pin,
              .Mode = GPIO_MODE_INPUT,
              .Pull = GPIO_NOPULL,
              .Speed = GPIO_SPEED_FREQ_LOW}},
    {.name = "IMU alert 1",
     .port = IMU_ALERT1_GPIO_Port,
     .conf = {.Pin = IMU_ALERT1_Pin,
              .Mode = GPIO_MODE_INPUT,
              .Pull = GPIO_NOPULL,
              .Speed = GPIO_SPEED_FREQ_LOW}},
    {.name = "LCD cs pin",
     .port = SPI1_DISP_CS_GPIO_Port,
     .conf = {.Pin = SPI1_DISP_CS_Pin,
              .Mode = GPIO_MODE_OUTPUT_PP,
              .Pull = GPIO_NOPULL,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "LCD dc pin",
     .port = SPI1_DISP_DC_GPIO_Port,
     .conf = {.Pin = SPI1_DISP_DC_Pin,
              .Mode = GPIO_MODE_OUTPUT_PP,
              .Pull = GPIO_PULLDOWN,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "LCD nrst pin",
     .port = DISP_NRST_GPIO_Port,
     .conf = {.Pin = DISP_NRST_Pin,
              .Mode = GPIO_MODE_OUTPUT_PP,
              .Pull = GPIO_PULLDOWN,
              .Speed = GPIO_SPEED_FREQ_LOW}}};

static const sGpioDef xModifGpioDefs[] = {
    {.name = "flash wp",
     .port = SPI_FLASH_WP_GPIO_Port,
     .conf = {.Pin = SPI_FLASH_WP_Pin,
              .Mode = GPIO_MODE_OUTPUT_PP,
              .Pull = GPIO_PULLUP,
              .Speed = GPIO_SPEED_FREQ_HIGH}},
    {.name = "flash qspi io 2",
     .port = SPI_FLASH_IO2_GPIO_Port,
     .conf = {.Pin = SPI_FLASH_IO2_Pin,
              .Mode = GPIO_MODE_AF_PP,
              .Alternate = GPIO_AF10_QUADSPI,
              .Pull = GPIO_NOPULL,
              .Speed = GPIO_SPEED_FREQ_HIGH}}};

static inline uint8_t MX_ExtiIndex(uint32_t pin)
{
  uint8_t ret = __CLZ(__RBIT(pin));
  assert(ret < ARRAY_DIM(psExtiArr));
  return ret;
}

static inline int32_t MX_Gpio_SanityCheck(pcsGpioDef psGpioDef)
{
  return (psGpioDef <= xStartGpioDefs) &&
             (psGpioDef >= &xStartGpioDefs[ARRAY_DIM(xStartGpioDefs) - 1]) ||
         (psGpioDef <= xModifGpioDefs) &&
             (psGpioDef >= &xModifGpioDefs[ARRAY_DIM(xModifGpioDefs) - 1]);
}

int32_t MX_Gpio_RegisterExti(pcsGpioDef psGpioDef)
{
  if (MX_Gpio_SanityCheck(psGpioDef))
  {
    return -1;
  }
  psExtiArr[MX_ExtiIndex(psGpioDef->conf.Pin)] = psGpioDef;
  return 0;
}

void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  for (size_t ii = 0;
       ii < ARRAY_DIM(xStartGpioDefs);
       ii++)
  {
    HAL_GPIO_Init(xStartGpioDefs[ii].port, &xStartGpioDefs[ii].conf);
    if ((GPIO_MODE_IT_RISING == xStartGpioDefs[ii].conf.Mode) ||
        (GPIO_MODE_IT_FALLING == xStartGpioDefs[ii].conf.Mode) ||
        (GPIO_MODE_IT_RISING_FALLING == xStartGpioDefs[ii].conf.Mode))
    {
      MX_Gpio_RegisterExti(&xStartGpioDefs[ii]);
    }
  }

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* USER CODE BEGIN 2 */

int32_t MX_Gpio_Set(pcsGpioDef psGpioDef, int32_t i32_state)
{
  if (MX_Gpio_SanityCheck(psGpioDef))
  {
    return -1;
  }
  HAL_GPIO_WritePin(psGpioDef->port,
                    psGpioDef->conf.Pin,
                    i32_state);
  return 0;
}

void HAL_GPIO_EXTI_Callback(uint16_t u16_pin)
{
  uint8_t index = MX_ExtiIndex(u16_pin);
  assert(psExtiArr[index]);
  MX_GPIO_EXTI_Callback(psExtiArr[index]);
}

pcsGpioDef MX_Gpio_ByName(const char *const name)
{
  pcsGpioDef ret = NULL;

  for (size_t ii = 0;
       ii < ARRAY_DIM(xStartGpioDefs);
       ii++)
  {
    if (!strcmp(name, xStartGpioDefs[ii].name))
    {
      ret = &xStartGpioDefs[ii];
      break;
    }
  }

  if (!ret)
  {
    for (size_t ii = 0;
         ii < ARRAY_DIM(xModifGpioDefs);
         ii++)
    {
      if (!strcmp(name, xModifGpioDefs[ii].name))
      {
        ret = &xModifGpioDefs[ii];
        break;
      }
    }
  }

  return ret;
}

const char *MX_Gpio_Name(pcsGpioDef psGpioDef)
{
  const char *ret = NULL;
  if (!MX_Gpio_SanityCheck(psGpioDef))
  {
    ret = psGpioDef->name;
  }
  return ret;
}

void MX_Gpio_Init(pcsGpioDef def)
{
  HAL_GPIO_Init(((struct sGpioDef *)def)->port,
                &((struct sGpioDef *)def)->conf);
}

void MX_Gpio_DeInit(pcsGpioDef def)
{
  HAL_GPIO_DeInit(((struct sGpioDef *)def)->port,
                  ((struct sGpioDef *)def)->conf.Pin);
}



/* USER CODE END 2 */
