#ifndef TEST_QUEUE_H
#define TEST_QUEUE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {
    uint8_t bytes[64 * 32];
    unsigned size;
    unsigned capacity;
    unsigned read;
    unsigned write;
    unsigned count;
} queue_t;
bool queue_init(queue_t *q, unsigned size, unsigned capacity);
bool queue_try_add(queue_t *q, const void *value);
bool queue_try_remove(queue_t *q, void *value);
#endif
