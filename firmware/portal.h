#ifndef CLOCKWORK_PORTAL_H
#define CLOCKWORK_PORTAL_H

#include <stdbool.h>

#include "config.h"

bool portal_start(void);
void portal_stop(void);
bool portal_take_config(clock_config_t *config);

#endif
