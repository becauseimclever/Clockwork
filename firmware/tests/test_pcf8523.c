#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hardware/i2c.h"
#include "pcf8523.h"

static i2c_inst_t device;
i2c_inst_t *i2c1 = &device;
static uint8_t regs[16], pointer;
static bool fail_io, stuck_os;
static unsigned configured;

unsigned i2c_init(i2c_inst_t *i2c, unsigned baudrate)
{ assert(i2c == i2c1 && baudrate == 100000); return baudrate; }
void gpio_set_function(uint32_t pin, int function)
{ assert((pin == 26 || pin == 27) && function == 3); ++configured; }
void gpio_pull_up(uint32_t pin) { assert(pin == 26 || pin == 27); }
int i2c_write_timeout_us(i2c_inst_t *i2c, uint8_t address, const uint8_t *src,
                         size_t len, bool nostop, unsigned timeout)
{
    assert(i2c == i2c1 && address == 0x68 && timeout > 0);
    if (fail_io) return -1;
    assert(len && src[0] + len - 1 <= sizeof regs);
    pointer = src[0];
    if (len == 1) assert(nostop);
    else {
        assert(!nostop);
        memcpy(regs + pointer, src + 1, len - 1);
        if (stuck_os) regs[3] |= 0x80;
    }
    return (int)len;
}
int i2c_read_timeout_us(i2c_inst_t *i2c, uint8_t address, uint8_t *dst,
                        size_t len, bool nostop, unsigned timeout)
{
    assert(i2c == i2c1 && address == 0x68 && !nostop && timeout > 0);
    if (fail_io) return -1;
    assert(pointer + len <= sizeof regs);
    memcpy(dst, regs + pointer, len);
    return (int)len;
}

int main(void)
{
    pcf8523_time_t time;
    pcf8523_init();
    assert(configured == 2);
    regs[0] = 0x28;
    regs[2] = 0xe3;
    regs[3] = 0x80;
    assert(pcf8523_read(&time) == PCF8523_STOPPED);
    /* 2024-02-29 12:34:56 UTC. */
    assert(pcf8523_set_unix(1709210096LL) == PCF8523_OK);
    assert(regs[0] == 0 && regs[2] == 3 && regs[7] == 4);
    assert(pcf8523_read(&time) == PCF8523_OK);
    assert(time.year == 2024 && time.month == 2 && time.day == 29 &&
           time.hour == 12 && time.minute == 34 && time.second == 56);
    assert(pcf8523_set_unix(4102444799LL) == PCF8523_OK);
    assert(pcf8523_read(&time) == PCF8523_OK);
    assert(time.year == 2099 && time.month == 12 && time.day == 31 &&
           time.hour == 23 && time.minute == 59 && time.second == 59);
    assert(pcf8523_set_unix(946684799LL) == PCF8523_INVALID_TIME);
    assert(pcf8523_set_unix(4102444800LL) == PCF8523_INVALID_TIME);
    regs[4] = 0x6a;
    assert(pcf8523_read(&time) == PCF8523_INVALID_TIME);
    fail_io = true;
    assert(pcf8523_read(&time) == PCF8523_IO_ERROR);
    assert(pcf8523_set_unix(1709210096LL) == PCF8523_IO_ERROR);
    fail_io = false;
    stuck_os = true;
    assert(pcf8523_set_unix(1709210096LL) == PCF8523_STOPPED);
    puts("PCF8523 tests passed.");
    return 0;
}
