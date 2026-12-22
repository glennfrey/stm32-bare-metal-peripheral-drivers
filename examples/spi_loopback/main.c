#include "board.h"
#include "spi.h"

int main(void)
{
    const uint8_t transmit[] = {0x00u, 0x55u, 0xA5u, 0xFFu};
    uint8_t receive[sizeof(transmit)] = {0u};
    uint8_t passed = 1u;
    size_t index;

    board_led_init();
    if (spi1_init(SPI_CLOCK_DIV_16) != DRIVER_OK) {
        while (1) {
        }
    }

    /* Physical loopback requires a jumper between PA6 (MISO) and PA7 (MOSI). */
    if (spi1_transfer(transmit, receive, sizeof(transmit), DRIVER_DEFAULT_TIMEOUT) != DRIVER_OK) {
        passed = 0u;
    }
    for (index = 0u; index < sizeof(transmit); ++index) {
        if (receive[index] != transmit[index]) {
            passed = 0u;
        }
    }

    if (passed != 0u) {
        board_led_on();
    }
    while (1) {
    }
}
