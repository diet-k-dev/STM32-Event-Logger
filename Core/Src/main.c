#include <stdint.h>

#include "stm32g474xx.h"
#include "systick.h"
#include "button.h"
#include "event_logger.h"
#include "lpuart.h"
#include "event_console.h"
#include "led.h"

int main()
{
    /* Initialize SysTick */
    SysTick_Init();

    LED_Init();

    /* Initialize button and EXTI */
    Button_Init();

    EventLogger_Init();
    LPUART1_Init();

    LPUART1_WriteString("STM32 EventLogger Started\r\n");
    EventConsole_Init();

    uint32_t previous_count = 0;
    uint8_t system_state = 0U;

    while (1)
    {
        Button_Process();

        uint32_t current_count = Button_GetEventCount();

        if (current_count != previous_count)
        {
            previous_count = current_count;

            /* Determine the next system state */
            uint8_t next_state = system_state ^ 1U;

            EventType_t event_type;

            if (next_state != 0U)
            {
                event_type = EVENT_SYSTEM_ON;
            }
            else
            {
                event_type = EVENT_SYSTEM_OFF;
            }

            if (EventLogger_RecordEvent(event_type))
            {
                system_state = next_state;
                LED_SetState(system_state);
            }
            else
            {
                LPUART1_WriteString(
                    "\r\nERROR: Event buffer full. Event rejected.\r\n"
                );
            }
        }

        EventConsole_Process();
    }

    /* Legacy Code - write to serial */
    /*
    while (1)
    {
        Button_Process();

        uint32_t current_count = Button_GetEventCount();

        if (current_count != previous_count)
        {
            previous_count = current_count;

            if (EventLogger_RecordEvent(EVENT_BUTTON_PRESSED))
            {
                uint32_t count = EventLogger_GetCount();

                const EventRecord_t *event =
                    EventLogger_GetEvent(count - 1U);

                LPUART1_WriteString("\r\nEvent ID: ");
                LPUART1_WriteUInt32(event->event_id);

                LPUART1_WriteString("\r\nType: BUTTON_PRESSED");

                LPUART1_WriteString("\r\nTimestamp: ");
                LPUART1_WriteUInt32(event->timestamp_ms);

                LPUART1_WriteString(" ms\r\n");
            }
            else
            {
                LPUART1_WriteString(
                    "\r\nERROR: Event buffer full. Event rejected.\r\n"
                );
            }

            GPIOA->ODR ^= (1UL << 5U);
        }
    }
    */

    /* Legacy Code */
    /* while (1)
    {
        Button_Process();
        
        uint32_t current_count = Button_GetEventCount();

        if (current_count != previous_count)
        {
            previous_count = current_count;

            EventLogger_RecordEvent(EVENT_BUTTON_PRESSED);

            * Toggle LD2 *
            GPIOA->ODR ^= (1UL << 5U);
        }
    }
    */
}