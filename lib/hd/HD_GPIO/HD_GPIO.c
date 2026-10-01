#include <main.h>

#include <HD_GPIO.h>
#include <gpio.h>

#include <stdint.h>
#include <string.h>

typedef struct sGpioDef
{
    void *pv_port;
    uint16_t u16_pin;
    const char *pcc_name;
} sGpioDef;

static sGpioDef sGpioDefs[] = {{.pcc_name = "capacitive touch set",
                                .u16_pin = TOUCH_SET_Pin,
                                .pv_port = TOUCH_SET_GPIO_Port},
                               {.pcc_name = "capacitive touch up",
                                .u16_pin = TOUCH_UP_Pin,
                                .pv_port = TOUCH_UP_GPIO_Port},
                               {.pcc_name = "capacitive touch down",
                                .u16_pin = TOUCH_DOWN_Pin,
                                .pv_port = TOUCH_DOWN_GPIO_Port},
                               {.pcc_name = "LCD rst",
                                .u16_pin = TOUCH_DOWN_Pin,
                                .pv_port = TOUCH_DOWN_GPIO_Port}};

const char *const HD_Gpio_ExtiName(uint16_t u16_pin)
{
    return HD_Gpio_ExtiByPin(u16_pin)->pcc_name;
}

const psGpioDef HD_Gpio_ExtiByPin(uint16_t u16_pin)
{
    for (uint32_t u32_index = 0;
         u32_index < sizeof(sGpioDefs) / sizeof(sGpioDefs[0]);
         u32_index++)
    {
        if (u16_pin == sGpioDefs[u32_index].u16_pin)
        {
            return &sGpioDefs[u32_index];
        }
    }
    assert_failed((uint8_t *)__FILE__, __LINE__);
    return NULL;
}

const psGpioDef HD_Gpio_ExtiByName(const char *pcc_name)
{
    for (uint32_t u32_index = 0;
         u32_index < sizeof(sGpioDefs) / sizeof(sGpioDefs[0]);
         u32_index++)
    {
        if (!strcmp(pcc_name, sGpioDefs[u32_index].pcc_name))
        {
            return &sGpioDefs[u32_index];
        }
    }
    assert_failed((uint8_t *)__FILE__, __LINE__);
    return NULL;
}

void HD_Gpio_Set(const psGpioDef psGpioDef,
                 int32_t state)
{
    MX_Gpio_Set(psGpioDef->pv_port,
                psGpioDef->u16_pin,
                state);
}

void MX_GPIO_EXTI_Callback(uint16_t u16_pin)
{
    HD_GPIO_EXTI_Callback(u16_pin);
}