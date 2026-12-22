#ifndef TIMERS_H
#define TIMERS_H

#include "driver_types.h"
#include "stm32f411_target.h"

driver_status_t tim3_pwm_init(uint32_t frequency_hz, uint32_t initial_duty_per_mille);
driver_status_t tim3_pwm_set_duty(uint32_t duty_per_mille);

#endif
