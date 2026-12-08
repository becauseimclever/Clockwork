#ifndef CLOCKWORK_TIME_SYNC_H
#define CLOCKWORK_TIME_SYNC_H

#include <stdbool.h>
#include <stdint.h>

#include "config.h"

void time_sync_start(const clock_config_t *config);
void time_sync_stop(void);
void time_sync_poll(void);
bool time_sync_unix_us(int64_t *result);
uint32_t time_sync_revision(void);

#endif
