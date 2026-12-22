#ifndef USART_H
#define USART_H

#include "driver_types.h"
#include "stm32f411_target.h"

#define USART2_RX_BUFFER_SIZE 64u

driver_status_t usart2_init(uint32_t baud_rate);
driver_status_t usart2_write_byte(uint8_t data, uint32_t timeout);
driver_status_t usart2_write(const uint8_t *data, size_t length, uint32_t timeout);
driver_status_t usart2_write_string(const char *text, uint32_t timeout);
driver_status_t usart2_read_byte(uint8_t *data, uint32_t timeout);
size_t usart2_available(void);
uint8_t usart2_rx_overflowed(void);

#endif
