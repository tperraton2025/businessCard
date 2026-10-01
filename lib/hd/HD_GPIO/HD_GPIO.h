#ifndef HD_GPIO_H
#define HD_GPIO_H

#include <i2s.h>
#include <stdint.h>

typedef struct sGpioDef *psGpioDef;

const psGpioDef HD_Gpio_ExtiByName(const char *pcc_name);

const char *const HD_Gpio_ExtiName(uint16_t u16_pin);

const char *HD_Gpio_Name(const psGpioDef psGpioDef);

const psGpioDef HD_Gpio_ExtiByPin(uint16_t u16_pin);
const psGpioDef HD_Gpio_ByName(const char *pcc_name);

int32_t HD_Gpio_Set(const psGpioDef psGpioDef,
                 const int32_t state);

void HD_GPIO_EXTI_Callback(uint16_t u16_pin);
#endif