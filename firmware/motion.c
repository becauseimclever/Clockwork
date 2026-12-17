#include "motion.h"

#include <stdbool.h>
#include <stdio.h>

#include "hardware/gpio.h"
#include "pico/time.h"

#ifdef CLOCKWORK_HARDWARE_CONFIG_HEADER
#include CLOCKWORK_HARDWARE_CONFIG_HEADER
#else
#include "hardware_config.h"
#endif
#include "motion_math.h"
#include "pin_config.h"

typedef enum {
    DISABLED,
    HOMING,
    VERIFYING,
    RUNNING,
    FAULT
} motion_state_t;

static const uint8_t sensor_pins[3][4] = CLOCKWORK_SENSOR_PINS;
static const int32_t sensor_reference[3][4] = CLOCKWORK_SENSOR_REFERENCE_SECONDS;
static const uint32_t periods[3] = {86400u, 3600u, 60u};
static motion_state_t state = DISABLED;
static bool previous[3][4];
static uint32_t position;
static uint32_t steps_per_day;
static uint32_t homing_step_limit;
static uint32_t steps_since_start;
static uint32_t steps_since_anchor;
static uint32_t steps_since_sensor[3];
static unsigned verified;
static uint64_t next_step_us;

static void driver_disable(void)
{
    gpio_put(CLOCKWORK_ENABLE_PIN, true);
}

static void fail(const char *message)
{
    driver_disable();
    state = FAULT;
    printf("Motor stopped: %s\n", message);
}

static bool valid_configuration(void)
{
    if (!pin_config_valid() ||
        CLOCKWORK_STEPS_PER_DAY < 1440u || CLOCKWORK_STEPS_PER_DAY > 10000000u ||
        CLOCKWORK_FAST_STEP_INTERVAL_US < 5000u || CLOCKWORK_HOMING_STEP_LIMIT == 0 ||
        CLOCKWORK_HOMING_STEP_LIMIT > CLOCKWORK_STEPS_PER_DAY + 4u ||
        CLOCKWORK_SENSOR_TOLERANCE_STEPS == 0 ||
        CLOCKWORK_SENSOR_TOLERANCE_STEPS >= CLOCKWORK_STEPS_PER_DAY / 5760u) return false;
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            if (sensor_reference[hand][i] < 0 ||
                (uint32_t)sensor_reference[hand][i] >= periods[hand]) return false;
        }
    }
    return true;
}

void motion_init(void)
{
    if (!pin_config_valid()) {
        printf("Motor disabled: invalid GPIO assignment.\n");
        state = FAULT;
        return;
    }
    gpio_init(CLOCKWORK_ENABLE_PIN);
    gpio_put(CLOCKWORK_ENABLE_PIN, true);
    gpio_set_dir(CLOCKWORK_ENABLE_PIN, GPIO_OUT);
    if (!CLOCKWORK_MOTION_ENABLED) {
        printf("Motor disabled: hardware calibration is not supplied.\n");
        return;
    }
    if (!valid_configuration()) {
        printf("Motor disabled: invalid hardware calibration.\n");
        state = FAULT;
        return;
    }
    steps_per_day = CLOCKWORK_STEPS_PER_DAY;
    homing_step_limit = CLOCKWORK_HOMING_STEP_LIMIT;
    gpio_init(CLOCKWORK_STEP_PIN);
    gpio_put(CLOCKWORK_STEP_PIN, false);
    gpio_set_dir(CLOCKWORK_STEP_PIN, GPIO_OUT);
    gpio_init(CLOCKWORK_DIR_PIN);
    gpio_put(CLOCKWORK_DIR_PIN, CLOCKWORK_MOTOR_DIRECTION_LEVEL);
    gpio_set_dir(CLOCKWORK_DIR_PIN, GPIO_OUT);
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            gpio_init(sensor_pins[hand][i]);
            gpio_set_dir(sensor_pins[hand][i], GPIO_IN);
            gpio_pull_up(sensor_pins[hand][i]);
            previous[hand][i] = !gpio_get(sensor_pins[hand][i]);
        }
    }
    gpio_put(CLOCKWORK_ENABLE_PIN, false);
    state = HOMING;
    next_step_us = time_us_64();
    printf("Motor ready; waiting for time before homing.\n");
}

static void step_motor(void)
{
    gpio_put(CLOCKWORK_STEP_PIN, true);
    busy_wait_us_32(CLOCKWORK_STEP_PULSE_US);
    gpio_put(CLOCKWORK_STEP_PIN, false);
    ++steps_since_start;
    if (state != HOMING) {
        position = (position + 1u) % steps_per_day;
        ++steps_since_anchor;
        for (unsigned i = 0; i < 3; ++i) ++steps_since_sensor[i];
    }
}

static void inspect_sensors(void)
{
    for (unsigned hand = 0; hand < 3; ++hand) {
        for (unsigned i = 0; i < 4; ++i) {
            bool active = !gpio_get(sensor_pins[hand][i]);
            bool edge = active && !previous[hand][i];
            previous[hand][i] = active;
            if (!edge) continue;
            if (state == HOMING && hand == 0) {
                position = motion_step_at_time((uint32_t)sensor_reference[0][i], steps_per_day);
                steps_since_anchor = 0;
                steps_since_sensor[0] = 0;
                state = VERIFYING;
                printf("Hour sensor reference found; verifying other hands.\n");
            } else if (state == VERIFYING || state == RUNNING) {
                if (!motion_sensor_matches(position, steps_per_day, periods[hand],
                                           (uint32_t)sensor_reference[hand][i],
                                           CLOCKWORK_SENSOR_TOLERANCE_STEPS)) {
                    fail("sensor position disagrees with calibrated gear phase");
                    return;
                }
                verified |= 1u << hand;
                steps_since_sensor[hand] = 0;
            }
        }
    }
    if (state == VERIFYING && (verified & 6u) == 6u) {
        state = RUNNING;
        printf("Hand references verified; setting clock.\n");
    }
}

void motion_update(int64_t unix_us, int32_t utc_offset_minutes)
{
    if (state == DISABLED || state == FAULT) return;
    inspect_sensors();
    if (state == FAULT) return;
    if (state == HOMING && steps_since_start >= homing_step_limit) {
        fail("hour reference not found within homing limit");
        return;
    }
    if (state == VERIFYING &&
        steps_since_anchor > steps_per_day / 96u + 2u * CLOCKWORK_SENSOR_TOLERANCE_STEPS + 2u) {
        fail("minute or second reference not found within verification limit");
        return;
    }
    if (state == RUNNING) {
        for (unsigned hand = 0; hand < 3; ++hand) {
            uint32_t limit = (uint32_t)(((uint64_t)steps_per_day * periods[hand] +
                                         345599u) / 345600u);
            if (steps_since_sensor[hand] > limit + 2u * CLOCKWORK_SENSOR_TOLERANCE_STEPS + 2u) {
                fail("expected sensor edge was not detected");
                return;
            }
        }
    }
    uint64_t now = time_us_64();
    if (now < next_step_us) return;
    if (state == RUNNING) {
        int64_t local_seconds = unix_us / 1000000 + (int64_t)utc_offset_minutes * 60;
        int64_t day_seconds = local_seconds % 86400;
        if (day_seconds < 0) day_seconds += 86400;
        uint32_t target = motion_step_at_time((uint32_t)day_seconds, steps_per_day);
        uint32_t forward = motion_forward_distance(position, target, steps_per_day);
        if (forward == 0) return;
        /* Small backward clock adjustments are handled by waiting, not a full-day sweep. */
        uint32_t backward = steps_per_day - forward;
        if (backward <= steps_per_day / 24u) return;
    }
    step_motor();
    next_step_us = now + CLOCKWORK_FAST_STEP_INTERVAL_US;
}
