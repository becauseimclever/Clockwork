#ifndef CLOCKWORK_MILLISECOND_MONITOR_H
#define CLOCKWORK_MILLISECOND_MONITOR_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint64_t timestamp_us;
    uint8_t sensor;
} millisecond_event_t;

bool millisecond_monitor_init(void);
bool millisecond_monitor_read(millisecond_event_t *event);
uint32_t millisecond_monitor_take_dropped(void);
void millisecond_monitor_poll(void);

#endif
