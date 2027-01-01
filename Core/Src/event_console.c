#include <stdint.h>
#include <string.h>

#include "event_console.h"
#include "lpuart.h"
#include "event_logger.h"

#define COMMAND_BUFFER_SIZE 32U

static char command_buffer[COMMAND_BUFFER_SIZE];
static uint32_t command_length = 0U;
static uint8_t discard_command = 0U;

static void EventConsole_PrintEvents(void)
{
    uint32_t count = EventLogger_GetCount();

    LPUART1_WriteString("\r\nStored events: ");
    LPUART1_WriteUInt32(count);
    LPUART1_WriteString("\r\n");

    for (uint32_t i = 0U; i < count; i++)
    {
        const EventRecord_t *event = EventLogger_GetEvent(i);

        if (event == 0)
        {
            continue;
        }

        LPUART1_WriteString("\r\nEvent ID: ");
        LPUART1_WriteUInt32(event->event_id);

        LPUART1_WriteString("\r\nType: ");

        switch (event->event_type)
        {
            case EVENT_SYSTEM_ON:
                LPUART1_WriteString("SYSTEM_ON");
                break;

            case EVENT_SYSTEM_OFF:
                LPUART1_WriteString("SYSTEM_OFF");
                break;

            default:
                LPUART1_WriteString("UNKNOWN");
                break;
        }

        LPUART1_WriteString("\r\nTimestamp: ");
        LPUART1_WriteUInt32(event->timestamp_ms);
        LPUART1_WriteString(" ms\r\n");
    }

    LPUART1_WriteString("\r\nEnd of records.\r\n");
}

static void EventConsole_ExecuteCommand(void)
{
    if (strcmp(command_buffer, "GET_EVENTS") == 0)
    {
        EventConsole_PrintEvents();
    }
    else if (strcmp(command_buffer, "GET_COUNT") == 0)
    {
        LPUART1_WriteString("\r\nStored events: ");
        LPUART1_WriteUInt32(EventLogger_GetCount());
        LPUART1_WriteString("\r\n");
    }
    else
    {
        LPUART1_WriteString("\r\nERROR: Unknown command.\r\n");
    }
}

void EventConsole_Init(void)
{
    command_length = 0U;
    command_buffer[0] = '\0';
    discard_command = 0U;

    LPUART1_WriteString("\r\nEvent console ready.\r\n");
    LPUART1_WriteString("Commands: GET_EVENTS, GET_COUNT\r\n");
}
/*
void EventConsole_Process(void)
{
    char received_character;

    while (LPUART1_TryReadChar(&received_character))
    {
        if (received_character == '\r' ||
            received_character == '\n')
        {
            if (command_length > 0U)
            {
                command_buffer[command_length] = '\0';

                EventConsole_ExecuteCommand();

                command_length = 0U;
                command_buffer[0] = '\0';
            }
        }
        else if (command_length < (COMMAND_BUFFER_SIZE - 1U))
        {
            command_buffer[command_length++] = received_character;
        }
        else
        {
            command_length = 0U;
            command_buffer[0] = '\0';

            LPUART1_WriteString(
                "\r\nERROR: Command too long.\r\n"
            );
        }
    }
}
*/

void EventConsole_Process(void)
{
    char received_character;

    while (LPUART1_TryReadChar(&received_character))
    {
        if (received_character == '\r' ||
            received_character == '\n')
        {
            if (discard_command)
            {
                LPUART1_WriteString(
                    "\r\nERROR: Command too long. Input discarded.\r\n"
                );
            }
            else if (command_length > 0U)
            {
                command_buffer[command_length] = '\0';

                EventConsole_ExecuteCommand();

                command_length = 0U;
                command_buffer[0] = '\0';
                discard_command = 0U;
            }
        }
        else if (discard_command)
        {
            continue;
        }
        else if (command_length < (COMMAND_BUFFER_SIZE - 1U))
        {
            command_buffer[command_length++] = received_character;
        }
        else
        {
            command_length = 0U;
            command_buffer[0] = '\0';
            discard_command = 1U;
        }
    }
}