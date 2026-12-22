#ifndef SPI_H
#define SPI_H

#include "driver_types.h"
#include "stm32f411_target.h"

typedef enum {
    SPI_CLOCK_DIV_2 = 0,
    SPI_CLOCK_DIV_4 = 1,
    SPI_CLOCK_DIV_8 = 2,
    SPI_CLOCK_DIV_16 = 3,
    SPI_CLOCK_DIV_32 = 4,
    SPI_CLOCK_DIV_64 = 5,
    SPI_CLOCK_DIV_128 = 6,
    SPI_CLOCK_DIV_256 = 7
} spi_clock_divider_t;

driver_status_t spi1_init(spi_clock_divider_t divider);
driver_status_t spi1_transfer_byte(uint8_t transmit, uint8_t *receive,
                                   uint32_t timeout);
driver_status_t spi1_transfer(const uint8_t *transmit, uint8_t *receive,
                              size_t length, uint32_t timeout);
void spi1_select(void);
void spi1_deselect(void);

#endif
