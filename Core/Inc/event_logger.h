#ifndef EVENT_LOGGER_H
#define EVENT_LOGGER_H

#include <stdint.h>

#define EVENT_LOGGER_CAPACITY 10U

typedef enum
{
    EVENT_NONE = 0,
    EVENT_SYSTEM_ON,
    EVENT_SYSTEM_OFF,

    EVENT_MAX
} EventType_t;

typedef struct
{
    uint32_t event_id;
    EventType_t event_type;
    uint32_t timestamp_ms;
} EventRecord_t;

void EventLogger_Init(void);
uint8_t EventLogger_RecordEvent(EventType_t event_type);
uint32_t EventLogger_GetCount(void);
const EventRecord_t *EventLogger_GetEvent(uint32_t index);
uint8_t EventLogger_IsFull(void);

#endif