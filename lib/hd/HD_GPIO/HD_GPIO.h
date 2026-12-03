#ifndef HD_GPIO_H
#define HD_GPIO_H

#include <stdint.h>

typedef const struct sGpioDef *pcsGpioDef;

pcsGpioDef HD_Gpio_ByName(const char *pcc_name);

const char *const HD_Gpio_Name(pcsGpioDef pcsGpioDef);
int32_t HD_Gpio_Set(pcsGpioDef pcsGpioDef, const int32_t state);
void HD_GPIO_Init(const char *pcc_name);
void HD_GPIO_EXTI_Callback(pcsGpioDef pcsGpioDef);
#endif