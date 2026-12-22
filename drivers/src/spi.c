#include "spi.h"
#include "gpio.h"

#define SPI1_CS_PIN 4u

static driver_status_t spi1_wait_mask(uint32_t mask, uint8_t set, uint32_t timeout)
{
    while ((((SPI1->SR & mask) != 0u) ? 1u : 0u) != set) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    return DRIVER_OK;
}

driver_status_t spi1_init(spi_clock_divider_t divider)
{
    const gpio_config_t spi_pins = {
        GPIO_MODE_ALTERNATE, GPIO_PUSH_PULL, GPIO_SPEED_VERY_HIGH,
        GPIO_NO_PULL, 5u
    };
    const gpio_config_t chip_select = {
        GPIO_MODE_OUTPUT, GPIO_PUSH_PULL, GPIO_SPEED_HIGH, GPIO_NO_PULL, 0u
    };

    if ((uint32_t)divider > 7u) {
        return DRIVER_INVALID_ARGUMENT;
    }

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    (void)RCC->APB2ENR;

    if ((gpio_init(GPIOA, 5u, &spi_pins) != DRIVER_OK) ||
        (gpio_init(GPIOA, 6u, &spi_pins) != DRIVER_OK) ||
        (gpio_init(GPIOA, 7u, &spi_pins) != DRIVER_OK) ||
        (gpio_init(GPIOA, SPI1_CS_PIN, &chip_select) != DRIVER_OK)) {
        return DRIVER_INVALID_ARGUMENT;
    }

    spi1_deselect();
    SPI1->CR1 = 0u;
    SPI1->CR2 = 0u;
    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI |
                ((uint32_t)divider << SPI_CR1_BR_Pos);
    SPI1->CR1 |= SPI_CR1_SPE;
    return DRIVER_OK;
}

driver_status_t spi1_transfer_byte(uint8_t transmit, uint8_t *receive,
                                   uint32_t timeout)
{
    driver_status_t status;

    if ((SPI1->CR1 & SPI_CR1_SPE) == 0u) {
        return DRIVER_IO_ERROR;
    }
    status = spi1_wait_mask(SPI_SR_TXE, 1u, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    SPI1->DR = transmit;

    status = spi1_wait_mask(SPI_SR_RXNE, 1u, timeout);
    if (status != DRIVER_OK) {
        return status;
    }
    if (receive != NULL) {
        *receive = (uint8_t)SPI1->DR;
    } else {
        (void)SPI1->DR;
    }
    return DRIVER_OK;
}

driver_status_t spi1_transfer(const uint8_t *transmit, uint8_t *receive,
                              size_t length, uint32_t timeout)
{
    size_t index;

    if (((transmit == NULL) && (receive == NULL)) || (length == 0u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    for (index = 0u; index < length; ++index) {
        const uint8_t outgoing = (transmit != NULL) ? transmit[index] : 0xFFu;
        uint8_t incoming = 0u;
        const driver_status_t status =
            spi1_transfer_byte(outgoing, &incoming, timeout);
        if (status != DRIVER_OK) {
            return status;
        }
        if (receive != NULL) {
            receive[index] = incoming;
        }
    }
    return DRIVER_OK;
}

void spi1_select(void)
{
    gpio_write(GPIOA, SPI1_CS_PIN, 0u);
}

void spi1_deselect(void)
{
    gpio_write(GPIOA, SPI1_CS_PIN, 1u);
}
