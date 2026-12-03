#include <main.h>

#include <HD_GPIO.h>
#include <core_assert.h>
#include <gpio.h>

#include <stdint.h>

#define HD_GPIO_DEFAULT_NAME "??????"

const char *HD_Gpio_Name(pcsGpioDef pcsGpioDef)
{
    const char *name = MX_Gpio_Name(pcsGpioDef);
    assert(name);
    return name ? name : HD_GPIO_DEFAULT_NAME;
}

pcsGpioDef HD_Gpio_ByName(const char *pcc_name)
{
    return MX_Gpio_ByName(pcc_name);
}

int32_t HD_Gpio_Set(pcsGpioDef pcsGpioDef,
                    const int32_t state)
{
    return MX_Gpio_Set(pcsGpioDef, state);
}

void MX_GPIO_EXTI_Callback(pcsGpioDef pcsGpioDef)
{
    HD_GPIO_EXTI_Callback(pcsGpioDef);
}

void HD_GPIO_Init(const char *pcc_name)
{
    pcsGpioDef def = HD_Gpio_ByName(pcc_name);
    MX_Gpio_Init(def);
}