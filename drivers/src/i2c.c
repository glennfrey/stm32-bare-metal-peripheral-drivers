#include "i2c.h"
#include "driver_math.h"
#include "gpio.h"

#define I2C1_FREQUENCY_MHZ 16u
#define I2C1_BUS_RATE_HZ   100000u

static void i2c1_stop(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
}

static driver_status_t i2c1_check_errors(void)
{
    const uint32_t errors = I2C_SR1_AF | I2C_SR1_ARLO | I2C_SR1_BERR | I2C_SR1_OVR;
    if ((I2C1->SR1 & errors) != 0u) {
        I2C1->SR1 &= ~errors;
        i2c1_stop();
        return DRIVER_IO_ERROR;
    }
    return DRIVER_OK;
}

static driver_status_t i2c1_wait_mask(uint32_t mask, uint32_t timeout)
{
    while ((I2C1->SR1 & mask) == 0u) {
        if (i2c1_check_errors() != DRIVER_OK) {
            return DRIVER_IO_ERROR;
        }
        if (timeout == 0u) {
            i2c1_stop();
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    return DRIVER_OK;
}

static void i2c1_clear_address(void)
{
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}

static driver_status_t i2c1_send_address(uint8_t address_7bit, uint8_t read,
                                         uint32_t timeout)
{
    driver_status_t status = i2c1_wait_mask(I2C_SR1_SB, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    I2C1->DR = (uint32_t)((address_7bit << 1) | ((read != 0u) ? 1u : 0u));
    status = i2c1_wait_mask(I2C_SR1_ADDR, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    return DRIVER_OK;
}

driver_status_t i2c1_init(void)
{
    const gpio_config_t i2c_pins = {
        GPIO_MODE_ALTERNATE, GPIO_OPEN_DRAIN, GPIO_SPEED_HIGH, GPIO_PULL_UP, 4u
    };

    if ((gpio_init(GPIOB, 8u, &i2c_pins) != DRIVER_OK) ||
        (gpio_init(GPIOB, 9u, &i2c_pins) != DRIVER_OK)) {
        return DRIVER_INVALID_ARGUMENT;
    }

    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC->APB1ENR;

    I2C1->CR1 = I2C_CR1_SWRST;
    I2C1->CR1 = 0u;
    I2C1->CR2 = I2C1_FREQUENCY_MHZ;
    I2C1->CCR = driver_i2c_standard_ccr(DRIVER_PCLK1_HZ, I2C1_BUS_RATE_HZ);
    I2C1->TRISE = I2C1_FREQUENCY_MHZ + 1u;
    I2C1->OAR1 = (1u << 14);
    I2C1->CR1 = I2C_CR1_PE;
    return DRIVER_OK;
}

driver_status_t i2c1_write(uint8_t address_7bit, const uint8_t *data,
                           size_t length, uint32_t timeout)
{
    size_t index;
    driver_status_t status;

    if ((address_7bit > 0x7Fu) || (data == NULL) || (length == 0u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    while ((I2C1->SR2 & I2C_SR2_BUSY) != 0u) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }

    I2C1->CR1 |= I2C_CR1_START;
    status = i2c1_send_address(address_7bit, 0u, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    i2c1_clear_address();

    for (index = 0u; index < length; ++index) {
        status = i2c1_wait_mask(I2C_SR1_TXE, timeout);
        if (status != DRIVER_OK) {
            return status;
        }
        I2C1->DR = data[index];
    }
    status = i2c1_wait_mask(I2C_SR1_BTF, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    i2c1_stop();
    return DRIVER_OK;
}

driver_status_t i2c1_read(uint8_t address_7bit, uint8_t *data,
                          size_t length, uint32_t timeout)
{
    size_t index = 0u;
    size_t remaining = length;
    driver_status_t status;

    if ((address_7bit > 0x7Fu) || (data == NULL) || (length == 0u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    while ((I2C1->SR2 & I2C_SR2_BUSY) != 0u) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }

    if (length == 1u) {
        I2C1->CR1 &= ~I2C_CR1_ACK;
    } else {
        I2C1->CR1 |= I2C_CR1_ACK;
    }

    I2C1->CR1 |= I2C_CR1_START;
    status = i2c1_send_address(address_7bit, 1u, timeout);
    if (status != DRIVER_OK) {
        I2C1->CR1 |= I2C_CR1_ACK;
        return status;
    }

    if (length == 1u) {
        i2c1_clear_address();
        i2c1_stop();
        status = i2c1_wait_mask(I2C_SR1_RXNE, timeout);
        if (status != DRIVER_OK) {
            I2C1->CR1 |= I2C_CR1_ACK;
            return status;
        }
        data[0] = (uint8_t)I2C1->DR;
        I2C1->CR1 |= I2C_CR1_ACK;
        return DRIVER_OK;
    }

    i2c1_clear_address();
    while (remaining > 2u) {
        status = i2c1_wait_mask(I2C_SR1_RXNE, timeout);
        if (status != DRIVER_OK) {
            I2C1->CR1 |= I2C_CR1_ACK;
            return status;
        }
        data[index++] = (uint8_t)I2C1->DR;
        --remaining;
    }

    status = i2c1_wait_mask(I2C_SR1_BTF, timeout);
    if (status != DRIVER_OK) {
        I2C1->CR1 |= I2C_CR1_ACK;
        return status;
    }
    I2C1->CR1 &= ~I2C_CR1_ACK;
    i2c1_stop();
    data[index++] = (uint8_t)I2C1->DR;
    data[index] = (uint8_t)I2C1->DR;
    I2C1->CR1 |= I2C_CR1_ACK;
    return DRIVER_OK;
}

driver_status_t i2c1_read_register(uint8_t address_7bit, uint8_t register_address,
                                   uint8_t *data, size_t length, uint32_t timeout)
{
    const driver_status_t write_status =
        i2c1_write(address_7bit, &register_address, 1u, timeout);
    if (write_status != DRIVER_OK) {
        return write_status;
    }
    return i2c1_read(address_7bit, data, length, timeout);
}
