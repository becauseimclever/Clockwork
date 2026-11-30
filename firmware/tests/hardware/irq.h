#ifndef TEST_IRQ_H
#define TEST_IRQ_H
#include <stdbool.h>
#include <stdint.h>
#define IO_IRQ_BANK0 0
void irq_set_enabled(uint32_t irq, bool enabled);
#endif
