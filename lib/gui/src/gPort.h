#ifndef GUI_PORT_H
#define GUI_PORT_H

#include <config.h>
#include <task_helpers.h>
#include <main.h>
#include <projdefs.h>

#include <gpio.h>
#include <runtime.h>
#include <tim.h>


#include <stddef.h>

#define pwm_start() HAL_TIM_PWM_Start(&htim_pwm, TIM_CHANNEL_1)
#define pwm_stop() HAL_TIM_PWM_Stop(&htim_pwm, TIM_CHANNEL_1)
#define pwm_set_dc(_pulse) MX_TIM3_PulseWidth(_pulse)



#endif
