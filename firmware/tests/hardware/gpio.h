#ifndef TEST_GPIO_H
#define TEST_GPIO_H
#include <stdbool.h>
#include <stdint.h>
#define GPIO_IN false
#define GPIO_OUT true
#define GPIO_IRQ_EDGE_FALL 4u
#define GPIO_FUNC_I2C 3
void gpio_init(uint32_t pin);
void gpio_set_function(uint32_t pin, int function);
void gpio_put(uint32_t pin, bool value);
void gpio_set_dir(uint32_t pin, bool output);
void gpio_pull_up(uint32_t pin);
bool gpio_get(uint32_t pin);
uint32_t gpio_get_irq_event_mask(uint32_t pin);
void gpio_acknowledge_irq(uint32_t pin, uint32_t events);
void gpio_add_raw_irq_handler_masked(uint32_t mask, void (*handler)(void));
void gpio_set_irq_enabled(uint32_t pin, uint32_t events, bool enabled);
#endif
