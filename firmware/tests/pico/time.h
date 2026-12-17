#ifndef TEST_TIME_H
#define TEST_TIME_H
#include <stdint.h>
uint64_t time_us_64(void);
void busy_wait_us_32(uint32_t delay_us);
#endif
