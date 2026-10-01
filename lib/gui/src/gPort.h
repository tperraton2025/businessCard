#ifndef GUI_PORT_H
#define GUI_PORT_H

#include <config.h>
#include <helper.h>
#include <main.h>
#include <projdefs.h>

#include <gpio.h>
#include <runtime.h>
#include <tim.h>

#include <taskSpi.h>

#include <stddef.h>

#define SPI_DC_PORT SPI1_DISP_DC_GPIO_Port
#define SPI_DC_PIN SPI1_DISP_DC_Pin
#define SPI_CS_PORT SPI1_DISP_CS_GPIO_Port
#define SPI_CS_PIN SPI1_DISP_CS_Pin

#define pin_write(_port, _pin, _state) HAL_GPIO_WritePin(_port, _pin, (GPIO_PinState)_state)
#define pwm_start() HAL_TIM_PWM_Start(&htim_pwm, TIM_CHANNEL_1)
#define pwm_stop() HAL_TIM_PWM_Stop(&htim_pwm, TIM_CHANNEL_1)
#define pwm_set_dc(_pulse) MX_TIM3_PulseWidth(_pulse)

#define spi_data() pin_write(SPI_DC_PORT, SPI1_DISP_DC_Pin, GPIO_PIN_SET)
#define spi_cmd() pin_write(SPI_DC_PORT, SPI1_DISP_DC_Pin, GPIO_PIN_RESET)
#define spi_cd(_cmd) pin_write(SPI_DC_PORT, SPI1_DISP_DC_Pin, (GPIO_PinState)_cmd)

#define rst_pin_active(_cmd) pin_write(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_RESET);
#define rst_pin_inactive(_cmd) pin_write(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_SET);

#define serial_transmit_blocking(_data, _len)    \
    do                                           \
    {                                            \
        iSendSpiRequest(_data, _len);            \
        ulTaskNotifyTake(pdTRUE, HAL_MAX_DELAY); \
    } while (0);

#define serial_transmit_async(_data, _len) \
    do                                     \
    {                                      \
        iSendSpiRequest(_data, _len);      \
    } while (0);

#if (GUI_TRANSMIT_BLOCKING == GUI_TRANSMIT_MODE)
#define serial_transmit(_data, _len) serial_transmit_blocking(_data, _len)
#else
#define serial_transmit(_data, _len) serial_transmit_async(_data, _len)
#endif

#endif
