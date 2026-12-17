#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "config.h"
#ifdef CLOCKWORK_HARDWARE_CONFIG_HEADER
#include CLOCKWORK_HARDWARE_CONFIG_HEADER
#else
#include "hardware_config.h"
#endif
#include "motion.h"
#include "motion_math.h"

static uint64_t fake_us;
static uint32_t physical_position = 21598;
static unsigned motor_steps;
static bool gpio_values[30];
static bool output[30];
static bool second_sensor_failed;

uint64_t time_us_64(void) { return fake_us; }
void gpio_init(uint32_t pin) { (void)pin; }
void gpio_pull_up(uint32_t pin) { (void)pin; }
void gpio_set_dir(uint32_t pin, bool is_output)
{
    if (pin < 30) output[pin] = is_output;
}
void gpio_put(uint32_t pin, bool value)
{
    if (pin >= 30) return;
    bool rising_step = pin == CLOCKWORK_STEP_PIN && !gpio_values[pin] && value;
    gpio_values[pin] = value;
    if (rising_step && output[CLOCKWORK_STEP_PIN] &&
        !gpio_values[CLOCKWORK_ENABLE_PIN] && gpio_values[CLOCKWORK_DIR_PIN] ==
        CLOCKWORK_MOTOR_DIRECTION_LEVEL) {
        physical_position = (physical_position + 1) % 86400;
        ++motor_steps;
    }
}
void busy_wait_us_32(uint32_t delay_us) { (void)delay_us; }
bool gpio_get(uint32_t pin)
{
    static const uint32_t periods[] = {86400, 3600, 60};
    unsigned hand = (pin - 4) / 4;
    unsigned sensor = (pin - 4) % 4;
    if (hand == 2 && second_sensor_failed) return true;
    return physical_position % periods[hand] != sensor * periods[hand] / 4;
}

static void test_configuration(void)
{
    clock_config_t config;
    const char *valid = "ssid=My+WiFi&password=12345678&ntp1=pool.ntp.org&ntp2=&ntp3=&offset=-330";
    assert(config_parse_form(valid, strlen(valid), &config));
    assert(strcmp(config.ssid, "My WiFi") == 0);
    assert(config.utc_offset_minutes == -330);
    const char *bad_escape = "ssid=a%00b&password=&ntp1=x&ntp2=&ntp3=&offset=0";
    assert(!config_parse_form(bad_escape, strlen(bad_escape), &config));
    const char *duplicate = "ssid=a&ssid=b&password=&ntp1=x&ntp2=&ntp3=&offset=0";
    assert(!config_parse_form(duplicate, strlen(duplicate), &config));
    const char *short_password = "ssid=a&password=123&ntp1=x&ntp2=&ntp3=&offset=0";
    assert(!config_parse_form(short_password, strlen(short_password), &config));
    const char *bad_offset = "ssid=a&password=&ntp1=x&ntp2=&ntp3=&offset=841";
    assert(!config_parse_form(bad_offset, strlen(bad_offset), &config));
}

static void test_pin_assignments(void)
{
    const uint8_t sensors[3][4] = CLOCKWORK_SENSOR_PINS;
    const uint8_t extra[] = CLOCKWORK_MILLISECOND_SENSOR_PINS;
    bool used[30] = {false};
    const uint8_t motor[] = {
        CLOCKWORK_ENABLE_PIN, CLOCKWORK_STEP_PIN, CLOCKWORK_DIR_PIN
    };
    for (unsigned i = 0; i < 3; ++i) {
        assert(motor[i] <= 22 && !used[motor[i]]);
        used[motor[i]] = true;
    }
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            uint8_t pin = sensors[hand][i];
            assert(pin <= 22 && !used[pin]);
            used[pin] = true;
        }
    }
    for (unsigned i = 0; i < 4; ++i) {
        assert(extra[i] <= 22 && !used[extra[i]]);
        used[extra[i]] = true;
    }
    assert(CLOCKWORK_LED_DATA_PIN <= 22 && !used[CLOCKWORK_LED_DATA_PIN]);
}

static void test_nominal_sensor_references(void)
{
    const int32_t reference[3][4] = CLOCKWORK_SENSOR_REFERENCE_SECONDS;
    static const uint32_t periods[] = {86400u, 3600u, 60u};
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            uint32_t step = motion_step_at_time((uint32_t)reference[hand][i], 86400u);
            assert(motion_sensor_matches(step, 86400u, periods[hand],
                                         (uint32_t)reference[hand][i], 0));
        }
    }
}

static void test_motion(void)
{
    assert(motion_step_at_time(86400, 86400) == 0);
    assert(motion_forward_distance(86399, 2, 86400) == 3);
    assert(motion_sensor_matches(86399, 86400, 60, 0, 1));
    assert(!motion_sensor_matches(86398, 86400, 60, 0, 1));

    motion_init();
    for (unsigned i = 0; i < 10000 && physical_position != 25000; ++i) {
        motion_update(25000LL * 1000000, 0);
        fake_us += 10000;
    }
    assert(physical_position == 25000);
    unsigned stopped = motor_steps;
    for (unsigned i = 0; i < 10; ++i) {
        motion_update(24999LL * 1000000, 0);
        fake_us += 10000;
    }
    assert(motor_steps == stopped);
    second_sensor_failed = true;
    for (unsigned i = 0; i < 100; ++i) {
        motion_update(26000LL * 1000000, 0);
        fake_us += 10000;
    }
    assert(motor_steps > stopped);
    assert(motor_steps - stopped < 25);
    assert(gpio_values[CLOCKWORK_ENABLE_PIN]);
}

int main(void)
{
    test_configuration();
    test_pin_assignments();
    test_nominal_sensor_references();
    test_motion();
    puts("Host tests passed.");
    return 0;
}
