#include "board.h"
#include "i2c.h"

#define MPU6050_ADDRESS_7BIT 0x68u
#define MPU6050_WHO_AM_I     0x75u
#define MPU6050_EXPECTED_ID  0x68u

int main(void)
{
    uint8_t identity = 0u;

    board_led_init();
    if (i2c1_init() != DRIVER_OK) {
        while (1) {
        }
    }

    if ((i2c1_read_register(MPU6050_ADDRESS_7BIT, MPU6050_WHO_AM_I,
                            &identity, 1u, DRIVER_DEFAULT_TIMEOUT) == DRIVER_OK) &&
        (identity == MPU6050_EXPECTED_ID)) {
        board_led_on();
    }

    while (1) {
    }
}
