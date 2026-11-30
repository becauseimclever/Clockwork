#ifndef CLOCKWORK_MOTION_MATH_H
#define CLOCKWORK_MOTION_MATH_H

#include <stdbool.h>
#include <stdint.h>

uint32_t motion_step_at_time(uint32_t seconds, uint32_t steps_per_day);
bool motion_sensor_matches(uint32_t step, uint32_t steps_per_day, uint32_t period_seconds,
                           uint32_t reference_seconds, uint32_t tolerance_steps);
uint32_t motion_forward_distance(uint32_t from, uint32_t to, uint32_t steps_per_day);

#endif
