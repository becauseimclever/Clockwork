#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hardware/gpio.h"
#include "millisecond_monitor.h"
#include "pico/util/queue.h"

static uint64_t fake_us;
static uint32_t pending[30];
static uint32_t enabled_mask;
static uint32_t registered_mask;
static unsigned configured;
static bool irq_enabled;
static bool fail_allocation;
static void (*irq_handler)(void);

uint64_t time_us_64(void) { return fake_us; }
void gpio_init(uint32_t pin) { (void)pin; ++configured; }
void gpio_set_dir(uint32_t pin, bool output) { (void)pin; assert(!output); }
void gpio_pull_up(uint32_t pin) { (void)pin; }
uint32_t gpio_get_irq_event_mask(uint32_t pin) { return pending[pin]; }
void gpio_acknowledge_irq(uint32_t pin, uint32_t events) { pending[pin] &= ~events; }
void gpio_add_raw_irq_handler_masked(uint32_t mask, void (*handler)(void))
{ registered_mask = mask; irq_handler = handler; }
void gpio_set_irq_enabled(uint32_t pin, uint32_t events, bool enabled)
{
    assert(events == GPIO_IRQ_EDGE_FALL && enabled);
    enabled_mask |= 1u << pin;
}
void irq_set_enabled(uint32_t irq, bool enabled) { (void)irq; irq_enabled = enabled; }
uint32_t save_and_disable_interrupts(void) { return 0; }
void restore_interrupts(uint32_t state) { (void)state; }

bool queue_init(queue_t *q, unsigned size, unsigned capacity)
{
    if (fail_allocation) return false;
    assert(capacity <= 64 && size <= 32);
    memset(q, 0, sizeof(*q));
    q->size = size;
    q->capacity = capacity;
    return true;
}
bool queue_try_add(queue_t *q, const void *value)
{
    if (q->count == q->capacity) return false;
    memcpy(q->bytes + q->write * q->size, value, q->size);
    q->write = (q->write + 1) % q->capacity;
    ++q->count;
    return true;
}
bool queue_try_remove(queue_t *q, void *value)
{
    if (q->count == 0) return false;
    memcpy(value, q->bytes + q->read * q->size, q->size);
    q->read = (q->read + 1) % q->capacity;
    --q->count;
    return true;
}

static void trigger(unsigned sensor, uint64_t at)
{
    fake_us = at;
    pending[16 + sensor] |= GPIO_IRQ_EDGE_FALL;
    irq_handler();
}

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "pin-conflict") == 0) {
        assert(!millisecond_monitor_init());
        assert(configured == 0 && !irq_enabled);
        return 0;
    }
    fail_allocation = argc > 1 && strcmp(argv[1], "alloc-fail") == 0;
    if (fail_allocation) {
        assert(!millisecond_monitor_init());
        assert(configured == 0 && !irq_enabled);
        return 0;
    }

    assert(millisecond_monitor_init());
    assert(configured == 4 && irq_enabled && irq_handler);
    assert(registered_mask == 0x000f0000u && enabled_mask == registered_mask);
    assert(millisecond_monitor_init() && configured == 4);
    for (unsigned i = 0; i < 4; ++i) trigger(i, 1000u + i);
    for (unsigned i = 0; i < 4; ++i) {
        millisecond_event_t event;
        assert(millisecond_monitor_read(&event));
        assert(event.sensor == i && event.timestamp_us == 1000u + i);
        assert(pending[16 + i] == 0);
    }
    assert(!millisecond_monitor_read(NULL));
    fake_us = 1500;
    pending[16] = pending[19] = GPIO_IRQ_EDGE_FALL;
    irq_handler();
    millisecond_event_t simultaneous;
    assert(millisecond_monitor_read(&simultaneous) && simultaneous.sensor == 0 &&
           simultaneous.timestamp_us == 1500);
    assert(millisecond_monitor_read(&simultaneous) && simultaneous.sensor == 3 &&
           simultaneous.timestamp_us == 1500);
    for (unsigned i = 0; i < 70; ++i) trigger(i % 4, 2000u + i);
    assert(millisecond_monitor_take_dropped() == 6);
    assert(millisecond_monitor_take_dropped() == 0);
    for (unsigned i = 0; i < 64; ++i) {
        millisecond_event_t event;
        assert(millisecond_monitor_read(&event));
        assert(event.sensor == i % 4 && event.timestamp_us == 2000u + i);
    }
    millisecond_event_t event;
    assert(!millisecond_monitor_read(&event));
    trigger(0, 1000001);
    trigger(1, 1000002);
    fake_us = 2000000;
    millisecond_monitor_poll();
    assert(!millisecond_monitor_read(&event));
    puts("Millisecond monitor tests passed.");
    return 0;
}
