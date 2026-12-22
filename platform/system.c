#include "stm32f411_target.h"

uint32_t SystemCoreClock = DRIVER_HSI_HZ;

void SystemInit(void)
{
    RCC->CR |= RCC_CR_HSION;
    while ((RCC->CR & RCC_CR_HSIRDY) == 0u) {
    }

    RCC->CFGR = 0u;
    RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_CSSON | RCC_CR_PLLON);
    FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    SCB->VTOR = FLASH_BASE;
    SystemCoreClock = DRIVER_HSI_HZ;
}
