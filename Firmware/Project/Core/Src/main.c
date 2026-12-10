
#include "stm32g4xx.h"

void delay(volatile uint32_t count)
{
    while (count--);
}

int main(void)
{
    /* Enable GPIOA clock */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

    /* Configure PA5 as general-purpose output */
    GPIOA->MODER &= ~(3U << (5 * 2));
    GPIOA->MODER |=  (1U << (5 * 2));

    /* Push-pull output */
    GPIOA->OTYPER &= ~(1U << 5);

    /* Low speed */
    GPIOA->OSPEEDR &= ~(3U << (5 * 2));

    /* No pull-up or pull-down */
    GPIOA->PUPDR &= ~(3U << (5 * 2));

    while (1)
    {
        /* Turn LED on */
        GPIOA->BSRR = (1U << 5);
        delay(1000000);

        /* Turn LED off */
        GPIOA->BSRR = (1U << (5 + 16));
        delay(1000000);
    }
}
