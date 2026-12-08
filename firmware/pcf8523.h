#ifndef CLOCKWORK_PCF8523_H
#define CLOCKWORK_PCF8523_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    unsigned year, month, day, hour, minute, second;
} pcf8523_time_t;

typedef enum {
    PCF8523_OK,
    PCF8523_IO_ERROR,
    PCF8523_INVALID_TIME,
    PCF8523_STOPPED
} pcf8523_result_t;

void pcf8523_init(void);
pcf8523_result_t pcf8523_read(pcf8523_time_t *time);
pcf8523_result_t pcf8523_set_unix(int64_t seconds);

#endif
