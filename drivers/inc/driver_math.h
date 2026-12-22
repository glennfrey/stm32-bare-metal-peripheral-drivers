#ifndef DRIVER_MATH_H
#define DRIVER_MATH_H

#include <stdint.h>

uint32_t driver_uart_brr(uint32_t peripheral_clock_hz, uint32_t baud_rate);
uint32_t driver_i2c_standard_ccr(uint32_t peripheral_clock_hz, uint32_t bus_rate_hz);
uint32_t driver_pwm_compare(uint32_t auto_reload, uint32_t duty_per_mille);
uint32_t driver_ring_next(uint32_t index, uint32_t size);

#endif
