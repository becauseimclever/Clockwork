#include "config.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static bool terminated(const char *s, size_t size)
{
    return memchr(s, '\0', size) != NULL;
}

bool config_validate(const clock_config_t *config)
{
    if (config == NULL || !terminated(config->ssid, sizeof(config->ssid)) ||
        !terminated(config->password, sizeof(config->password)) ||
        config->ssid[0] == '\0' || config->utc_offset_minutes < -720 ||
        config->utc_offset_minutes > 840) {
        return false;
    }
    size_t password_length = strlen(config->password);
    if (password_length != 0 && password_length < 8) return false;
    for (unsigned i = 0; i < 3; ++i) {
        if (!terminated(config->ntp[i], sizeof(config->ntp[i])) ||
            (i == 0 && config->ntp[i][0] == '\0')) return false;
        for (const unsigned char *p = (const unsigned char *)config->ntp[i]; *p; ++p) {
            if (!isalnum(*p) && *p != '.' && *p != '-') return false;
        }
    }
    return true;
}

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool decode(const char *source, size_t length, char *out, size_t capacity)
{
    size_t n = 0;
    for (size_t i = 0; i < length; ++i) {
        unsigned char c = (unsigned char)source[i];
        if (c == '+') {
            c = ' ';
        } else if (c == '%') {
            if (i + 2 >= length) return false;
            int hi = hex_value(source[++i]);
            int lo = hex_value(source[++i]);
            if (hi < 0 || lo < 0) return false;
            c = (unsigned char)((hi << 4) | lo);
        }
        if (c == 0 || c < 32 || c == 127 || n + 1 >= capacity) return false;
        out[n++] = (char)c;
    }
    out[n] = '\0';
    return true;
}

bool config_parse_form(const char *body, size_t length, clock_config_t *config)
{
    if (body == NULL || config == NULL) return false;
    clock_config_t parsed = {0};
    unsigned seen = 0;
    size_t pos = 0;
    while (pos < length) {
        size_t end = pos;
        while (end < length && body[end] != '&') ++end;
        size_t equals = pos;
        while (equals < end && body[equals] != '=') ++equals;
        if (equals == end) return false;
        char key[16];
        if (!decode(body + pos, equals - pos, key, sizeof(key))) return false;
        char *destination = NULL;
        size_t capacity = 0;
        unsigned bit = 0;
        char offset[16];
        if (strcmp(key, "ssid") == 0) {
            destination = parsed.ssid; capacity = sizeof(parsed.ssid); bit = 1u;
        } else if (strcmp(key, "password") == 0) {
            destination = parsed.password; capacity = sizeof(parsed.password); bit = 2u;
        } else if (strcmp(key, "ntp1") == 0) {
            destination = parsed.ntp[0]; capacity = sizeof(parsed.ntp[0]); bit = 4u;
        } else if (strcmp(key, "ntp2") == 0) {
            destination = parsed.ntp[1]; capacity = sizeof(parsed.ntp[1]); bit = 8u;
        } else if (strcmp(key, "ntp3") == 0) {
            destination = parsed.ntp[2]; capacity = sizeof(parsed.ntp[2]); bit = 16u;
        } else if (strcmp(key, "offset") == 0) {
            destination = offset; capacity = sizeof(offset); bit = 32u;
        } else {
            return false;
        }
        if ((seen & bit) || !decode(body + equals + 1, end - equals - 1, destination, capacity)) return false;
        seen |= bit;
        if (bit == 32u) {
            char *tail;
            long value = strtol(offset, &tail, 10);
            if (offset[0] == '\0' || *tail != '\0' || value < -720 || value > 840) return false;
            parsed.utc_offset_minutes = (int32_t)value;
        }
        pos = end + 1;
    }
    if (seen != 63u || !config_validate(&parsed)) return false;
    *config = parsed;
    return true;
}
