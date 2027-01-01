#include "event_logger.h"
#include "systick.h"

static EventRecord_t event_buffer[EVENT_LOGGER_CAPACITY];

static uint32_t event_count;
static uint32_t next_event_id;

void EventLogger_Init(void)
{
    event_count = 0U;
    next_event_id = 1U;

    for (uint32_t i = 0U; i < EVENT_LOGGER_CAPACITY; i++)
    {
        event_buffer[i].event_id = 0U;
        event_buffer[i].event_type = EVENT_NONE;
        event_buffer[i].timestamp_ms = 0U;
    }
}

uint8_t EventLogger_RecordEvent(EventType_t event_type)
{
    /* Reject unsupported event types */
    if (event_type <= EVENT_NONE || event_type >= EVENT_MAX)
    {
        return 0U;
    }

    if (EventLogger_IsFull())
    {
        return 0U;
    }

    EventRecord_t *event = &event_buffer[event_count];

    event->event_id = next_event_id;
    event->event_type = event_type;
    event->timestamp_ms = millis();

    event_count++;
    next_event_id++;

    return 1U;
}

uint32_t EventLogger_GetCount(void)
{
    return event_count;
}

const EventRecord_t *EventLogger_GetEvent(uint32_t index)
{
    if (index >= event_count)
    {
        return 0;
    }

    return &event_buffer[index];
}

uint8_t EventLogger_IsFull(void)
{
    return (event_count >= EVENT_LOGGER_CAPACITY) ? 1U : 0U;
}