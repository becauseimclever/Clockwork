#ifndef CLOCKWORK_HARDWARE_CONFIG_H
#define CLOCKWORK_HARDWARE_CONFIG_H

#include <stdbool.h>
#include <stdint.h>

/* Calibrate every field before changing this to true. */
#define CLOCKWORK_MOTION_ENABLED false
/* DRV8825 control signals; set direction after verifying the motor wiring. */
#define CLOCKWORK_ENABLE_PIN 16u
#define CLOCKWORK_STEP_PIN 17u
#define CLOCKWORK_DIR_PIN 18u
#define CLOCKWORK_MOTOR_DIRECTION_LEVEL 0u
#define CLOCKWORK_STEP_PULSE_US 3u

/* Rows: hour, minute, second. Columns: north, east, south, west. */
#define CLOCKWORK_SENSOR_PINS \
    { { 0, 1, 2, 3 }, { 4, 5, 6, 7 }, { 8, 9, 10, 11 } }

/* Millisecond sensors (north, east, south, west) and LED data. */
#define CLOCKWORK_MILLISECOND_SENSOR_PINS { 12, 13, 14, 15 }
#define CLOCKWORK_LED_DATA_PIN 20u

/* Nominal display time at each sensor, in seconds:
 * hour row within a 24-hour day; minute within an hour; second within a minute.
 * Adjust for magnet placement and measured activation edges before enabling.
 */
#define CLOCKWORK_SENSOR_REFERENCE_SECONDS \
    { { 3600, 25200, 46800, 68400 }, \
      { 30, 930, 1830, 2730 }, \
      { 0, 15, 30, 45 } }

/* Measured DRV8825 step pulses per full 24-hour hour-ring revolution. */
#define CLOCKWORK_STEPS_PER_DAY 0u
/* Set only after validating motor torque, timing, gear mesh, and homing. */
#define CLOCKWORK_FAST_STEP_INTERVAL_US 0u
#define CLOCKWORK_HOMING_STEP_LIMIT 0u
#define CLOCKWORK_SENSOR_TOLERANCE_STEPS 0u

#endif
