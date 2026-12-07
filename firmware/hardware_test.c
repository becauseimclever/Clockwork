#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

/* Bench wiring, independent of the clock firmware configuration. */
#define MOTOR_PINS { 16, 17, 18, 19 }
/* Rows: hour, minute, second, millisecond. Columns: north, east, south, west. */
#define SENSOR_PINS \
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }

/* GP0/GP1 carry hour sensors, so UART0 TX uses the free GP28 (header pin 34). */
#define TEST_UART uart0
#define TEST_UART_TX_PIN 28u
#define TEST_UART_BAUD 115200u
#define TEST_STEP_INTERVAL_US 3000u
#define TEST_HALF_STEPS_PER_REV 4096u
#define TEST_STATUS_INTERVAL_US 1000000u
#define SENSOR_COUNT 16u

static const uint8_t motor_pins[4] = MOTOR_PINS;
static const uint8_t sensor_pins[SENSOR_COUNT] = SENSOR_PINS;
static const uint8_t half_steps[8] = {1, 3, 2, 6, 4, 12, 8, 9};
static const char *const ring_names[4] = {"hour", "minute", "second", "millisecond"};
static const char direction_names[4] = {'N', 'E', 'S', 'W'};

static uint32_t activations[SENSOR_COUNT];
static volatile uint32_t steps;

static bool step_motor(repeating_timer_t *timer)
{
    static unsigned sequence;
    (void)timer;
    sequence = (sequence + 1u) % 8u;
    for (unsigned i = 0; i < 4; ++i) {
        gpio_put(motor_pins[i], (half_steps[sequence] & (1u << i)) != 0);
    }
    ++steps;
    return true;
}

static void report(const char *format, ...)
{
    char line[256];
    va_list args;
    va_start(args, format);
    vsnprintf(line, sizeof line, format, args);
    va_end(args);
    fputs(line, stdout);
    uart_puts(TEST_UART, line);
}

static uint16_t read_sensors(void)
{
    uint16_t active = 0;
    for (unsigned i = 0; i < SENSOR_COUNT; ++i) {
        /* A3144 outputs are open-collector and pull low near a magnet. */
        if (!gpio_get(sensor_pins[i])) active |= (uint16_t)(1u << i);
    }
    return active;
}

static void format_active(uint16_t active, char *text, size_t size)
{
    size_t used = 0;
    text[0] = '\0';
    for (unsigned i = 0; i < SENSOR_COUNT && used + 16u < size; ++i) {
        if (active & (1u << i)) {
            used += (size_t)snprintf(text + used, size - used, "%s%s-%c",
                                     used ? " " : "", ring_names[i / 4u],
                                     direction_names[i % 4u]);
        }
    }
    if (!used) snprintf(text, size, "none");
}

int main(void)
{
    stdio_init_all();
    uart_init(TEST_UART, TEST_UART_BAUD);
    gpio_set_function(TEST_UART_TX_PIN, UART_FUNCSEL_NUM(TEST_UART, TEST_UART_TX_PIN));

    sleep_ms(2000);
    report("\r\nClockwork hardware test: motor + Hall sensors\r\n");
    bool led_available = cyw43_arch_init() == 0;
    if (!led_available) report("Onboard LED unavailable: CYW43 init failed.\r\n");

    for (unsigned i = 0; i < 4; ++i) {
        gpio_init(motor_pins[i]);
        gpio_put(motor_pins[i], false);
        gpio_set_dir(motor_pins[i], GPIO_OUT);
    }
    for (unsigned i = 0; i < SENSOR_COUNT; ++i) {
        gpio_init(sensor_pins[i]);
        gpio_set_dir(sensor_pins[i], GPIO_IN);
        gpio_pull_up(sensor_pins[i]);
    }
    sleep_ms(1);

    report("Motor IN1-IN4: GP%u GP%u GP%u GP%u, half-step every %u us\r\n",
           motor_pins[0], motor_pins[1], motor_pins[2], motor_pins[3],
           TEST_STEP_INTERVAL_US);
    for (unsigned ring = 0; ring < 4; ++ring) {
        report("%s N/E/S/W: GP%u GP%u GP%u GP%u\r\n", ring_names[ring],
               sensor_pins[ring * 4u], sensor_pins[ring * 4u + 1u],
               sensor_pins[ring * 4u + 2u], sensor_pins[ring * 4u + 3u]);
    }
    report("Onboard LED is on while any Hall sensor is active.\r\n");

    uint16_t previous = read_sensors();
    char text[128];
    format_active(previous, text, sizeof text);
    report("Initially active: %s\r\n", text);
    bool led_on = previous != 0;
    if (led_available) cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);

    repeating_timer_t step_timer;
    /* A negative delay keeps a fixed step period regardless of callback time. */
    if (!add_repeating_timer_us(-(int64_t)TEST_STEP_INTERVAL_US, step_motor, NULL,
                                &step_timer)) {
        report("Could not start motor timer; test stopped.\r\n");
        for (;;) tight_loop_contents();
    }

    uint64_t next_status = time_us_64() + TEST_STATUS_INTERVAL_US;
    for (;;) {
        uint64_t now = time_us_64();
        uint16_t active = read_sensors();
        if (active != previous) {
            uint16_t changed = active ^ previous;
            for (unsigned i = 0; i < SENSOR_COUNT; ++i) {
                if (!(changed & (1u << i))) continue;
                bool on = (active & (1u << i)) != 0;
                if (on) ++activations[i];
                report("%10llu us step %lu: %s-%c GP%u %s (count %lu)\r\n",
                       (unsigned long long)now, (unsigned long)steps,
                       ring_names[i / 4u], direction_names[i % 4u], sensor_pins[i],
                       on ? "ACTIVE" : "released", (unsigned long)activations[i]);
            }
            previous = active;
            if (led_available && led_on != (active != 0)) {
                led_on = active != 0;
                cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
            }
        }

        if (now >= next_status) {
            uint32_t total = steps;
            format_active(active, text, sizeof text);
            report("status: %lu half-steps (%lu.%02lu motor rev), active: %s\r\n",
                   (unsigned long)total,
                   (unsigned long)(total / TEST_HALF_STEPS_PER_REV),
                   (unsigned long)(total % TEST_HALF_STEPS_PER_REV * 100u /
                                   TEST_HALF_STEPS_PER_REV),
                   text);
            next_status += TEST_STATUS_INTERVAL_US;
        }
    }
}
