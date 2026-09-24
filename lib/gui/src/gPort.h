#ifndef GUI_PORT_H
#define GUI_PORT_H

#include <config.h>
#include <main.h>
#include <projdefs.h>
#include <taskHelpers.h>

#include <gpio.h>
#include <runtime.h>
#include <tim.h>

#include <taskSpi.h>

#include <stddef.h>
#include <stdint.h>

#define SPI_DC_PORT SPI1_DISP_DC_GPIO_Port
#define SPI_DC_PIN SPI1_DISP_DC_Pin
#define SPI_CS_PORT SPI1_DISP_CS_GPIO_Port
#define SPI_CS_PIN SPI1_DISP_CS_Pin

#define write_pin(_port, _pin, _state) HAL_GPIO_WritePin(_port, _pin, (GPIO_PinState)_state)
#define start_pwm() HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1)
#define stop_pwm() HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1)
#define set_pwm(_pulse) MX_TIM3_PulseWidth(_pulse)

#define spi_data() write_pin(SPI_DC_PORT, SPI1_DISP_DC_Pin, GPIO_PIN_SET)
#define spi_cmd() write_pin(SPI_DC_PORT, SPI1_DISP_DC_Pin, GPIO_PIN_RESET)
#define spi_cd(_cmd) write_pin(SPI_DC_PORT, SPI1_DISP_DC_Pin, (GPIO_PinState)_cmd)

#define lcd_assert_rst_pin(_cmd) write_pin(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_RESET);
#define lcd_deassert_rst_pin(_cmd) write_pin(DISP_NRST_GPIO_Port, DISP_NRST_Pin, GPIO_PIN_SET);

#define spi_select() write_pin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
#define spi_unsel() write_pin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);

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
