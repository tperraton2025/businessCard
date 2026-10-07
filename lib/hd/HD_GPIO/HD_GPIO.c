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

#if defined(TOUCH_SET_Pin) && defined(TOUCH_SET_GPIO_Port) && \
    defined(TOUCH_UP_Pin) && defined(TOUCH_UP_GPIO_Port) &&   \
    defined(TOUCH_DOWN_Pin) && defined(TOUCH_DOWN_GPIO_Port)
static sGpioDef sGpioExtiDefs[] = {
    {.pcc_name = "capacitive touch set",
     .u16_pin = TOUCH_SET_Pin,
     .pv_port = TOUCH_SET_GPIO_Port},
    {.pcc_name = "capacitive touch up",
     .u16_pin = TOUCH_UP_Pin,
     .pv_port = TOUCH_UP_GPIO_Port},
    {.pcc_name = "capacitive touch down",
     .u16_pin = TOUCH_DOWN_Pin,
     .pv_port = TOUCH_DOWN_GPIO_Port},
};
#endif

static sGpioDef sGpioOutDefs[] = {{.pcc_name = "LCD cs pin",
                                   .u16_pin = SPI1_DISP_CS_Pin,
                                   .pv_port = SPI1_DISP_CS_GPIO_Port},
                                  {.pcc_name = "LCD dc pin",
                                   .u16_pin = SPI1_DISP_DC_Pin,
                                   .pv_port = SPI1_DISP_DC_GPIO_Port},
                                  {.pcc_name = "LCD nrst pin",
                                   .u16_pin = DISP_NRST_Pin,
                                   .pv_port = DISP_NRST_GPIO_Port}};

#if defined(TOUCH_SET_Pin) && defined(TOUCH_SET_GPIO_Port) && \
    defined(TOUCH_UP_Pin) && defined(TOUCH_UP_GPIO_Port) &&   \
    defined(TOUCH_DOWN_Pin) && defined(TOUCH_DOWN_GPIO_Port)

const char *const HD_Gpio_ExtiName(uint16_t u16_pin)
{
    return HD_Gpio_ExtiByPin(u16_pin)->pcc_name;
}

const psGpioDef HD_Gpio_ExtiByPin(uint16_t u16_pin)
{
    for (uint32_t u32_index = 0;
         u32_index < sizeof(sGpioExtiDefs) / sizeof(sGpioExtiDefs[0]);
         u32_index++)
    {
        if (u16_pin == sGpioExtiDefs[u32_index].u16_pin)
        {
            return &sGpioExtiDefs[u32_index];
        }
    }
    assert_failed((uint8_t *)__FILE__, __LINE__);
    return NULL;
}
#endif

const char *HD_Gpio_Name(const psGpioDef psGpioDef)
{
    return psGpioDef->pcc_name;
}

const psGpioDef HD_Gpio_ByName(const char *pcc_name)
{

#if defined(TOUCH_SET_Pin) && defined(TOUCH_SET_GPIO_Port) && \
    defined(TOUCH_UP_Pin) && defined(TOUCH_UP_GPIO_Port) &&   \
    defined(TOUCH_DOWN_Pin) && defined(TOUCH_DOWN_GPIO_Port)
    for (uint32_t u32_index = 0;
         u32_index < sizeof(sGpioExtiDefs) / sizeof(sGpioExtiDefs[0]);
         u32_index++)
    {
        if (!strcmp(pcc_name, sGpioExtiDefs[u32_index].pcc_name))
        {
            return &sGpioExtiDefs[u32_index];
        }
    }
#endif

    for (uint32_t u32_index = 0;
         u32_index < sizeof(sGpioOutDefs) / sizeof(sGpioOutDefs[0]);
         u32_index++)
    {
        if (!strcmp(pcc_name, sGpioOutDefs[u32_index].pcc_name))
        {
            return &sGpioOutDefs[u32_index];
        }
    }
    assert_failed((uint8_t *)__FILE__, __LINE__);
    return NULL;
}

int32_t HD_Gpio_Set(const psGpioDef psGpioDef,
                    int32_t state)
{
    return MX_Gpio_Set(psGpioDef->pv_port,
                       psGpioDef->u16_pin,
                       state);
}

void MX_GPIO_EXTI_Callback(uint16_t u16_pin)
{
    HD_GPIO_EXTI_Callback(u16_pin);
}