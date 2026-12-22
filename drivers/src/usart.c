#include "usart.h"
#include "driver_math.h"
#include "gpio.h"

static volatile uint8_t rx_buffer[USART2_RX_BUFFER_SIZE];
static volatile uint32_t rx_head;
static volatile uint32_t rx_tail;
static volatile uint8_t rx_overflow;

driver_status_t usart2_init(uint32_t baud_rate)
{
    const gpio_config_t tx_pin = {
        GPIO_MODE_ALTERNATE, GPIO_PUSH_PULL, GPIO_SPEED_HIGH, GPIO_NO_PULL, 7u
    };
    const gpio_config_t rx_pin = {
        GPIO_MODE_ALTERNATE, GPIO_PUSH_PULL, GPIO_SPEED_HIGH, GPIO_PULL_UP, 7u
    };
    const uint32_t brr = driver_uart_brr(DRIVER_PCLK1_HZ, baud_rate);

    if ((brr == 0u) || (brr > 0xFFFFu)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    if ((gpio_init(GPIOA, 2u, &tx_pin) != DRIVER_OK) ||
        (gpio_init(GPIOA, 3u, &rx_pin) != DRIVER_OK)) {
        return DRIVER_INVALID_ARGUMENT;
    }

    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;

    USART2->CR1 = 0u;
    USART2->CR2 = 0u;
    USART2->CR3 = 0u;
    USART2->BRR = brr;
    rx_head = 0u;
    rx_tail = 0u;
    rx_overflow = 0u;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
    NVIC_EnableIRQ(USART2_IRQn);
    return DRIVER_OK;
}

driver_status_t usart2_write_byte(uint8_t data, uint32_t timeout)
{
    while ((USART2->SR & USART_SR_TXE) == 0u) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    USART2->DR = data;
    return DRIVER_OK;
}

driver_status_t usart2_write(const uint8_t *data, size_t length, uint32_t timeout)
{
    size_t index;
    if ((data == NULL) || (length == 0u)) {
        return DRIVER_INVALID_ARGUMENT;
    }
    for (index = 0u; index < length; ++index) {
        const driver_status_t status = usart2_write_byte(data[index], timeout);
        if (status != DRIVER_OK) {
            return status;
        }
    }
    while ((USART2->SR & USART_SR_TC) == 0u) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    return DRIVER_OK;
}

driver_status_t usart2_write_string(const char *text, uint32_t timeout)
{
    if (text == NULL) {
        return DRIVER_INVALID_ARGUMENT;
    }
    while (*text != '\0') {
        const driver_status_t status = usart2_write_byte((uint8_t)*text++, timeout);
        if (status != DRIVER_OK) {
            return status;
        }
    }
    while ((USART2->SR & USART_SR_TC) == 0u) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    return DRIVER_OK;
}

driver_status_t usart2_read_byte(uint8_t *data, uint32_t timeout)
{
    if (data == NULL) {
        return DRIVER_INVALID_ARGUMENT;
    }
    while (rx_head == rx_tail) {
        if (timeout == 0u) {
            return DRIVER_TIMEOUT;
        }
        --timeout;
    }
    *data = rx_buffer[rx_tail];
    rx_tail = driver_ring_next(rx_tail, USART2_RX_BUFFER_SIZE);
    return DRIVER_OK;
}

size_t usart2_available(void)
{
    const uint32_t head = rx_head;
    const uint32_t tail = rx_tail;
    if (head >= tail) {
        return head - tail;
    }
    return USART2_RX_BUFFER_SIZE - tail + head;
}

uint8_t usart2_rx_overflowed(void)
{
    const uint8_t was_set = rx_overflow;
    rx_overflow = 0u;
    return was_set;
}

void USART2_IRQHandler(void)
{
    if ((USART2->SR & USART_SR_RXNE) != 0u) {
        const uint8_t data = (uint8_t)USART2->DR;
        const uint32_t next = driver_ring_next(rx_head, USART2_RX_BUFFER_SIZE);
        if (next == rx_tail) {
            rx_overflow = 1u;
        } else {
            rx_buffer[rx_head] = data;
            rx_head = next;
        }
    }
}
