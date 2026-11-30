#ifndef CLOCKWORK_MOTION_H
#define CLOCKWORK_MOTION_H

#include <stdint.h>

void motion_init(void);
void motion_update(int64_t unix_us, int32_t utc_offset_minutes);

#endif
