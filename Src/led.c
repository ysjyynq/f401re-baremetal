#include "led.h"
#include <stdint.h>

// STM32F401RE registers. The Nucleo user LED (LD2) is on PA5.
#define RCC_BASE 0x40023800U
#define GPIOA_BASE 0x40020000U

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30U))

#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00U))
#define GPIOA_ODR (*(volatile uint32_t *)(GPIOA_BASE + 0x14U))
#define GPIOA_BSRR (*(volatile uint32_t *)(GPIOA_BASE + 0x18U))

#define LED_PIN 5U

void LED_Init(void)
{
    RCC_AHB1ENR |= 1U; // Enable the GPIOA clock.
    (void)RCC_AHB1ENR; // Allow the clock to take effect.

    // Set PA5 mode to 01 (output), preserving all other pins.
    GPIOA_MODER = (GPIOA_MODER & ~(3U << (2U * LED_PIN))) | (1U << (2U * LED_PIN));
}

void LED_Toggle(void) { GPIOA_ODR ^= 1U << LED_PIN; }

void LED_On(void) { GPIOA_BSRR = (1U << LED_PIN); }

void LED_Off(void) { GPIOA_BSRR = (1U << (LED_PIN + 16U)); }