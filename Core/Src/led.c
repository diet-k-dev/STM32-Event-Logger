#include <stdint.h>

#include "stm32g474xx.h"
#include "led.h"

#define LED_PIN (1UL << 5U)

void LED_Init(void)
{
    /* Enable GPIOA peripheral clock. */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

    /* Read back to ensure clock enable has taken effect. */
    (void)RCC->AHB2ENR;

    /* Configure PA5 as general-purpose output. */
    GPIOA->MODER &= ~(3UL << (5U * 2U));
    GPIOA->MODER |=  (1UL << (5U * 2U));

    /* Initialize LED to OFF. */
    LED_SetState(0U);
}

void LED_SetState(uint8_t state)
{
    if (state != 0U)
    {
        GPIOA->BSRR = LED_PIN;
    }
    else
    {
        GPIOA->BSRR = (LED_PIN << 16U);
    }
}