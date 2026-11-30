#ifndef CLOCKWORK_CONFIG_H
#define CLOCKWORK_CONFIG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    char ssid[33];
    char password[64];
    char ntp[3][64];
    int32_t utc_offset_minutes;
} clock_config_t;

bool config_validate(const clock_config_t *config);
bool config_parse_form(const char *body, size_t length, clock_config_t *config);
bool config_load(clock_config_t *config);
bool config_save(const clock_config_t *config);

#endif
