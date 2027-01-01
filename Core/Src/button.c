#include "stm32g474xx.h"
#include "systick.h"
#include "button.h"

#define BUTTON_PIN       13U
#define BUTTON_EXTI_LINE (1UL << BUTTON_PIN)
#define DEBOUNCE_TIME_MS 50U

typedef enum
{
    BUTTON_IDLE,
    BUTTON_DEBOUNCE_PRESS,
    BUTTON_PRESSED,
    BUTTON_DEBOUNCE_RELEASE
} ButtonState_t;

typedef struct
{
    uint8_t edge_detected;
    uint8_t pressed;
} ButtonInputSnapshot_t;

static volatile uint8_t button_edge_pending = 0U;

static ButtonState_t button_state = BUTTON_IDLE;
static uint32_t debounce_start_time = 0U;

static volatile uint32_t button_event_count = 0U;

static ButtonInputSnapshot_t Button_GetInputSnapshot(void)
{
    ButtonInputSnapshot_t snapshot;

    uint32_t primask = __get_PRIMASK();

    __disable_irq();

    snapshot.edge_detected = button_edge_pending;
    button_edge_pending = 0U;

    snapshot.pressed = ((GPIOC->IDR & BUTTON_EXTI_LINE) != 0U) ? 1U : 0U;

    __set_PRIMASK(primask);

    return snapshot;
}

void Button_Init(void)
{
    /* 1. Enable GPIOC clock */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
    (void)RCC->AHB2ENR;

    /* 2. Configure PC13 as input. */
    GPIOC->MODER &= ~(3UL << (BUTTON_PIN * 2U));

    /* 3. Enable SYSCFG clock */
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;

    /* 4. ROUTE EXTI13 to GPIOC */
    SYSCFG->EXTICR[3] &= ~(0xFUL << 4U);
    SYSCFG->EXTICR[3] |=  (0x2UL << 4U);

    /* 5. Configure rising-edge detection */
    EXTI->FTSR1 &= ~BUTTON_EXTI_LINE;
    EXTI->RTSR1 |= BUTTON_EXTI_LINE;

    button_edge_pending = 0U;
    button_state = BUTTON_IDLE;
    debounce_start_time = 0U;
    button_event_count = 0U;

    /* 6. Clear any previously pending interrupt */
    EXTI->PR1 = BUTTON_EXTI_LINE;
    
    /* 7. Unmask EXTI13 */
    EXTI->IMR1 |= BUTTON_EXTI_LINE;

    /* 8. Configure and enable NVIC */
    NVIC_SetPriority(EXTI15_10_IRQn, 2U);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* Interrupt handler for EXTI lines 10 to 15 */
void EXTI15_10_IRQHandler(void)
{
    if ((EXTI->PR1 & BUTTON_EXTI_LINE) != 0U)
    {
        /* Clear pending interrupt */
        EXTI->PR1 = BUTTON_EXTI_LINE;
        button_edge_pending = 1U;
    }
}

void Button_Process(void)
{
    ButtonInputSnapshot_t input = Button_GetInputSnapshot();
    uint32_t now = millis();

    switch(button_state)
    {
        case BUTTON_IDLE:
            if (input.pressed != 0U)
            {
                debounce_start_time = now;
                button_state = BUTTON_DEBOUNCE_PRESS;
            }
            break;

        case BUTTON_DEBOUNCE_PRESS:
            if (input.edge_detected != 0U)
            {
                debounce_start_time = now;
            }
            else if ((uint32_t)(now - debounce_start_time) >= DEBOUNCE_TIME_MS)
            {
                if (input.pressed != 0U)
                {
                    button_event_count++;
                    button_state = BUTTON_PRESSED;
                }
                else
                {
                    button_state = BUTTON_IDLE;
                }
            }
            break;
        
        case BUTTON_PRESSED:
            if (input.pressed == 0U)
            {
                debounce_start_time = now;
                button_state = BUTTON_DEBOUNCE_RELEASE;
            }
            break;

        case BUTTON_DEBOUNCE_RELEASE:
            if (input.edge_detected != 0U)
            {
                debounce_start_time = now;
            }    
            else if ((uint32_t)(now - debounce_start_time) >= DEBOUNCE_TIME_MS)
            {
                if (input.pressed == 0U)
                {
                    button_state = BUTTON_IDLE;
                }
                else
                {
                    button_state = BUTTON_PRESSED;
                }
            }
            break;
        
        default:
            button_state = BUTTON_IDLE;
            break;
    }
}

uint32_t Button_GetEventCount(void)
{
    return button_event_count;
}