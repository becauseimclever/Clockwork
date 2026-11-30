#include "millisecond_monitor.h"

#include <limits.h>
#include <stdio.h>

#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "pico/time.h"
#include "pico/util/queue.h"

#ifdef CLOCKWORK_HARDWARE_CONFIG_HEADER
#include CLOCKWORK_HARDWARE_CONFIG_HEADER
#else
#include "hardware_config.h"
#endif
#include "pin_config.h"

#define EVENT_QUEUE_CAPACITY 64u
#define EVENTS_PER_POLL 32u
#define REPORT_INTERVAL_US 1000000ULL

static const uint8_t sensor_pins[4] = CLOCKWORK_MILLISECOND_SENSOR_PINS;
static queue_t events;
static bool initialized;
static volatile uint32_t dropped;
static uint32_t observed[4];
static uint32_t lost;
static millisecond_event_t last_event;
static bool have_event;
static uint64_t next_report_us;

static void sensor_irq(void)
{
    for (unsigned i = 0; i < 4; ++i) {
        uint32_t pending = gpio_get_irq_event_mask(sensor_pins[i]) & GPIO_IRQ_EDGE_FALL;
        if (pending == 0) continue;
        gpio_acknowledge_irq(sensor_pins[i], pending);
        millisecond_event_t event = {time_us_64(), (uint8_t)i};
        if (!queue_try_add(&events, &event) && dropped != UINT32_MAX) ++dropped;
    }
}

bool millisecond_monitor_init(void)
{
    if (initialized) return true;
    if (!pin_config_valid()) {
        printf("Millisecond monitor disabled: invalid pin configuration.\n");
        return false;
    }
    if (!queue_init(&events, sizeof(millisecond_event_t), EVENT_QUEUE_CAPACITY)) {
        printf("Millisecond monitor disabled: unable to allocate event queue.\n");
        return false;
    }
    uint32_t mask = 0;
    for (unsigned i = 0; i < 4; ++i) {
        gpio_init(sensor_pins[i]);
        gpio_set_dir(sensor_pins[i], GPIO_IN);
        gpio_pull_up(sensor_pins[i]);
        mask |= 1u << sensor_pins[i];
    }
    gpio_add_raw_irq_handler_masked(mask, sensor_irq);
    for (unsigned i = 0; i < 4; ++i) {
        gpio_set_irq_enabled(sensor_pins[i], GPIO_IRQ_EDGE_FALL, true);
    }
    initialized = true;
    next_report_us = time_us_64() + REPORT_INTERVAL_US;
    irq_set_enabled(IO_IRQ_BANK0, true);
    printf("Millisecond sensor monitoring enabled; crossings are not time measurements.\n");
    return true;
}

bool millisecond_monitor_read(millisecond_event_t *event)
{
    return initialized && event && queue_try_remove(&events, event);
}

uint32_t millisecond_monitor_take_dropped(void)
{
    uint32_t interrupt_state = save_and_disable_interrupts();
    uint32_t result = dropped;
    dropped = 0;
    restore_interrupts(interrupt_state);
    return result;
}

void millisecond_monitor_poll(void)
{
    if (!initialized) return;
    millisecond_event_t event;
    for (unsigned i = 0; i < EVENTS_PER_POLL && millisecond_monitor_read(&event); ++i) {
        if (observed[event.sensor] != UINT32_MAX) ++observed[event.sensor];
        last_event = event;
        have_event = true;
    }
    uint32_t newly_lost = millisecond_monitor_take_dropped();
    lost = UINT32_MAX - lost < newly_lost ? UINT32_MAX : lost + newly_lost;
    uint64_t now = time_us_64();
    if (now < next_report_us) return;
    next_report_us = now + REPORT_INTERVAL_US;
    if (have_event) {
        static const char *names[] = {"N", "E", "S", "W"};
        printf("Millisecond sensors: N=%lu E=%lu S=%lu W=%lu; last=%s at %llu us; dropped=%lu\n",
               (unsigned long)observed[0], (unsigned long)observed[1],
               (unsigned long)observed[2], (unsigned long)observed[3],
               names[last_event.sensor], (unsigned long long)last_event.timestamp_us,
               (unsigned long)lost);
    } else if (lost != 0) {
        printf("Millisecond sensors: dropped=%lu events.\n", (unsigned long)lost);
    }
    for (unsigned i = 0; i < 4; ++i) observed[i] = 0;
    lost = 0;
    have_event = false;
}
