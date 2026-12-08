#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "hardware/watchdog.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include "config.h"
#include "pcf8523.h"
#include "portal.h"
#include "time_sync.h"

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

typedef enum { NETWORK_OFF, NETWORK_CONNECTING, NETWORK_ONLINE, NETWORK_SETUP } network_state_t;
static network_state_t network_state;
static clock_config_t network_config;
static absolute_time_t connect_deadline;

static void report(const char *format, ...);

static void start_setup(void)
{
    cyw43_arch_disable_sta_mode();
    if (portal_start()) {
        network_state = NETWORK_SETUP;
        report("Wi-Fi setup AP: Clockwork Setup, http://192.168.4.1/\r\n");
    } else {
        network_state = NETWORK_OFF;
        report("Wi-Fi setup failed; motor and RTC test continue offline.\r\n");
    }
}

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

static void network_start(void)
{
    if (!config_load(&network_config)) {
        start_setup();
        return;
    }
    cyw43_arch_enable_sta_mode();
    uint32_t auth = network_config.password[0] ? CYW43_AUTH_WPA2_AES_PSK : CYW43_AUTH_OPEN;
    if (cyw43_arch_wifi_connect_async(network_config.ssid, network_config.password, auth) != 0) {
        start_setup();
        return;
    }
    network_state = NETWORK_CONNECTING;
    connect_deadline = make_timeout_time_ms(20000);
    report("Connecting to configured Wi-Fi.\r\n");
}

static void network_poll(void)
{
    if (network_state == NETWORK_OFF) return;
    cyw43_arch_poll();
    time_sync_poll();
    if (network_state == NETWORK_CONNECTING) {
        int status = cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA);
        if (status == CYW43_LINK_UP) {
            report("Wi-Fi connected; starting NTP.\r\n");
            time_sync_start(&network_config);
            network_state = NETWORK_ONLINE;
        } else if (status < 0 || time_reached(connect_deadline)) {
            report("Wi-Fi unavailable; starting setup AP.\r\n");
            start_setup();
        }
    } else if (network_state == NETWORK_ONLINE) {
        if (cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA) != CYW43_LINK_UP) {
            report("Wi-Fi disconnected; starting setup AP.\r\n");
            time_sync_stop();
            start_setup();
        }
    } else {
        clock_config_t updated;
        if (portal_take_config(&updated)) {
            report("Configuration saved; restarting in two seconds.\r\n");
            absolute_time_t deadline = make_timeout_time_ms(2000);
            while (!time_reached(deadline)) {
                cyw43_arch_poll();
                sleep_ms(5);
            }
            watchdog_reboot(0, 0, 0);
            for (;;) tight_loop_contents();
        }
    }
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
    if (!led_available) report("Onboard LED and Wi-Fi unavailable: CYW43 init failed.\r\n");
    pcf8523_init();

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

    if (led_available) network_start();
    uint64_t next_status = time_us_64() + TEST_STATUS_INTERVAL_US;
    uint64_t next_rtc_attempt = 0;
    uint32_t rtc_revision = 0;
    for (;;) {
        network_poll();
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
            pcf8523_time_t rtc;
            pcf8523_result_t result = pcf8523_read(&rtc);
            if (result == PCF8523_OK) {
                report("RTC UTC: %04u-%02u-%02u %02u:%02u:%02u\r\n",
                       rtc.year, rtc.month, rtc.day, rtc.hour, rtc.minute, rtc.second);
            } else if (result == PCF8523_STOPPED) {
                report("RTC: oscillator stopped or lost power; awaiting NTP.\r\n");
            } else if (result == PCF8523_INVALID_TIME) {
                report("RTC: invalid time or 12-hour mode; awaiting NTP.\r\n");
            } else {
                report("RTC: I2C read failed; check wiring and power.\r\n");
            }
            next_status += TEST_STATUS_INTERVAL_US;
        }
        uint32_t revision = time_sync_revision();
        if (revision != rtc_revision && now >= next_rtc_attempt) {
            int64_t unix_us;
            if (time_sync_unix_us(&unix_us) &&
                pcf8523_set_unix(unix_us / 1000000) == PCF8523_OK) {
                rtc_revision = revision;
                report("RTC updated from NTP (UTC).\r\n");
            } else {
                report("RTC: NTP update failed; retrying in 5 seconds.\r\n");
                next_rtc_attempt = now + 5000000u;
            }
        }
    }
}
