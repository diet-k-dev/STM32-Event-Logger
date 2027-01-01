#include "stm32g474xx.h"
#include "systick.h"

static volatile uint32_t system_ticks = 0;

void SysTick_Init(void)
{
    /* Disable systick during configuration. */
    SysTick->CTRL = 0;

    /* Configure a 1 ms interval. */
    SysTick->LOAD = (SystemCoreClock / 1000U) - 1U;

    /* Clear current counter. */
    SysTick->VAL = 0;

    /* Enable SysTick interrupt and processor clock. */
    SysTick->CTRL = 
        SysTick_CTRL_CLKSOURCE_Msk |
        SysTick_CTRL_TICKINT_Msk   |
        SysTick_CTRL_ENABLE_Msk;
}

void SysTick_Handler(void)
{
    system_ticks++;
}

uint32_t millis(void)
{
    return system_ticks;
}

void delay_ms(uint32_t milliseconds)
{
    uint32_t start = millis();

    while ((uint32_t)(millis() - start) < milliseconds)
    {}
}