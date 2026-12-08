#ifndef TEST_I2C_H
#define TEST_I2C_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { int unused; } i2c_inst_t;
extern i2c_inst_t *i2c1;
unsigned i2c_init(i2c_inst_t *i2c, unsigned baudrate);
int i2c_write_timeout_us(i2c_inst_t *i2c, uint8_t address, const uint8_t *src,
                         size_t len, bool nostop, unsigned timeout);
int i2c_read_timeout_us(i2c_inst_t *i2c, uint8_t address, uint8_t *dst,
                        size_t len, bool nostop, unsigned timeout);
#endif
