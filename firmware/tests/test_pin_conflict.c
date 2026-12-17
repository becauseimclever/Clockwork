#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "motion.h"

static unsigned gpio_calls;

uint64_t time_us_64(void) { return 0; }
void busy_wait_us_32(uint32_t delay_us) { (void)delay_us; }
void gpio_init(uint32_t pin) { (void)pin; ++gpio_calls; }
void gpio_put(uint32_t pin, bool value) { (void)pin; (void)value; ++gpio_calls; }
void gpio_set_dir(uint32_t pin, bool output) { (void)pin; (void)output; ++gpio_calls; }
void gpio_pull_up(uint32_t pin) { (void)pin; ++gpio_calls; }
bool gpio_get(uint32_t pin) { (void)pin; ++gpio_calls; return true; }

int main(void)
{
    motion_init();
    motion_update(1704067200000000LL, 0);
    assert(gpio_calls == 0);
    return 0;
}
