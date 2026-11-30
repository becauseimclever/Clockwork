#include "motion_math.h"

uint32_t motion_step_at_time(uint32_t seconds, uint32_t steps_per_day)
{
    return (uint32_t)(((uint64_t)(seconds % 86400u) * steps_per_day + 43200u) / 86400u)
           % steps_per_day;
}

bool motion_sensor_matches(uint32_t step, uint32_t steps_per_day, uint32_t period_seconds,
                           uint32_t reference_seconds, uint32_t tolerance_steps)
{
    uint64_t cycle = (uint64_t)steps_per_day * period_seconds;
    uint64_t actual = ((uint64_t)step * 86400u) % cycle;
    uint64_t expected = (uint64_t)reference_seconds * steps_per_day;
    uint64_t distance = actual > expected ? actual - expected : expected - actual;
    if (distance > cycle - distance) distance = cycle - distance;
    return distance <= (uint64_t)tolerance_steps * 86400u;
}

uint32_t motion_forward_distance(uint32_t from, uint32_t to, uint32_t steps_per_day)
{
    return to >= from ? to - from : steps_per_day - from + to;
}
