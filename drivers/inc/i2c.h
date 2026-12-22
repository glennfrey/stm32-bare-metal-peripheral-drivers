#ifndef I2C_H
#define I2C_H

#include "driver_types.h"
#include "stm32f411_target.h"

driver_status_t i2c1_init(void);
driver_status_t i2c1_write(uint8_t address_7bit, const uint8_t *data,
                           size_t length, uint32_t timeout);
driver_status_t i2c1_read(uint8_t address_7bit, uint8_t *data,
                          size_t length, uint32_t timeout);
driver_status_t i2c1_read_register(uint8_t address_7bit, uint8_t register_address,
                                   uint8_t *data, size_t length, uint32_t timeout);

#endif
