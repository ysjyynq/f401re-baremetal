#include "button.h"

#define RCC_BASE 0x40023800U
#define GPIOC_BASE 0x40020800U

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30U))
#define GPIOC_MODER (*(volatile uint32_t *)(GPIOC_BASE + 0x00U))
#define GPIOC_PUPDR (*(volatile uint32_t *)(GPIOC_BASE + 0x0CU))
#define GPIOC_IDR (*(volatile uint32_t *)(GPIOC_BASE + 0x10U))

#define BUTTON_PIN 13U

void Button_Init(void)
{
    RCC_AHB1ENR |= (1U << 2); // Enable GPIOC.
    (void)RCC_AHB1ENR;

    GPIOC_MODER &= ~(3U << (2U * BUTTON_PIN)); // PC13 input.
    GPIOC_PUPDR &= ~(3U << (2U * BUTTON_PIN)); // B1 has an external pull-up.
}

uint8_t Button_Read(void) { return (GPIOC_IDR & (1U << BUTTON_PIN)) == 0U; }
