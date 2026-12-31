#include "stm32h753xx.h"

int main(void)
{
    // 1. Enable GPIOB clock
    RCC->AHB4ENR |= (1U << 1);

    // 2. Configure PB0 and PB14 as output
    GPIOB->MODER &= ~(3U << 0);
    GPIOB->MODER |=  (1U << 0);

    GPIOB->MODER &= ~(3U << 28);
    GPIOB->MODER |=  (1U << 28);

    // 3. Select push-pull
    GPIOB->OTYPER &= ~(1U << 0);
    GPIOB->OTYPER &= ~(1U << 14);

    // 4. Select medium output speed
    GPIOB->OSPEEDR &= ~(3U << 0);
    GPIOB->OSPEEDR |=  (1U << 0);

    GPIOB->OSPEEDR &= ~(3U << 28);
    GPIOB->OSPEEDR |=  (1U << 28);

    // 5. Disable pull-up/pull-down
    GPIOB->PUPDR &= ~(3U << 0);
    GPIOB->PUPDR &= ~(3U << 28);

    while (1)
    {
        // Both LEDs ON
        GPIOB->BSRR = (1U << 0) | (1U << 14);

        for (volatile int i = 0; i < 500000; i++);

        // Both LEDs OFF
        GPIOB->BSRR = (1U << 16) | (1U << 30);

        for (volatile int i = 0; i < 500000; i++);
    }
}
