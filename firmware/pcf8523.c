#include "pcf8523.h"

#include <stddef.h>

#include "hardware/gpio.h"
#include "hardware/i2c.h"

#define RTC_I2C i2c1
#define RTC_ADDRESS 0x68
#define RTC_TIMEOUT_US 3000u

static bool read_registers(uint8_t reg, uint8_t *data, size_t count)
{
    return i2c_write_timeout_us(RTC_I2C, RTC_ADDRESS, &reg, 1, true,
                                RTC_TIMEOUT_US) == 1 &&
           i2c_read_timeout_us(RTC_I2C, RTC_ADDRESS, data, count, false,
                               RTC_TIMEOUT_US) == (int)count;
}

static bool write_registers(const uint8_t *data, size_t count)
{
    return i2c_write_timeout_us(RTC_I2C, RTC_ADDRESS, data, count, false,
                                RTC_TIMEOUT_US) == (int)count;
}

void pcf8523_init(void)
{
    i2c_init(RTC_I2C, 100000);
    gpio_set_function(26, GPIO_FUNC_I2C);
    gpio_set_function(27, GPIO_FUNC_I2C);
    gpio_pull_up(26);
    gpio_pull_up(27);
}

static unsigned days_in_month(unsigned year, unsigned month)
{
    static const uint8_t lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return lengths[month - 1] + (month == 2 && year % 4 == 0);
}

static bool decode(uint8_t value, unsigned max, unsigned *out)
{
    if ((value & 15u) > 9 || (value >> 4) > 9) return false;
    *out = (value >> 4) * 10u + (value & 15u);
    return *out <= max;
}

static uint8_t bcd(unsigned value)
{
    return (uint8_t)((value / 10u << 4) | (value % 10u));
}

pcf8523_result_t pcf8523_read(pcf8523_time_t *time)
{
    uint8_t control, data[7];
    if (!time) return PCF8523_INVALID_TIME;
    if (!read_registers(0, &control, 1) || !read_registers(3, data, sizeof data))
        return PCF8523_IO_ERROR;
    if ((control & 0x20u) || (data[0] & 0x80u)) return PCF8523_STOPPED;
    /* A 12-hour clock must be set by NTP before it can be read here. */
    if (control & 0x08u) return PCF8523_INVALID_TIME;
    pcf8523_time_t t;
    unsigned year;
    if (!decode(data[0] & 0x7fu, 59, &t.second) ||
        !decode(data[1] & 0x7fu, 59, &t.minute) ||
        !decode(data[2] & 0x3fu, 23, &t.hour) ||
        !decode(data[3] & 0x3fu, 31, &t.day) ||
        !decode(data[5] & 0x1fu, 12, &t.month) ||
        !decode(data[6], 99, &year) || t.month == 0 || t.day == 0)
        return PCF8523_INVALID_TIME;
    t.year = year + 2000u;
    if (t.day > days_in_month(t.year, t.month)) return PCF8523_INVALID_TIME;
    *time = t;
    return PCF8523_OK;
}

pcf8523_result_t pcf8523_set_unix(int64_t seconds)
{
    /* PCF8523 stores two-digit years; restrict to 2000-2099. */
    if (seconds < 946684800LL || seconds >= 4102444800LL)
        return PCF8523_INVALID_TIME;
    uint32_t days = (uint32_t)(seconds / 86400);
    unsigned remainder = (unsigned)(seconds % 86400);
    unsigned weekday = (days + 4u) % 7u;
    days -= 10957u;
    unsigned year = 2000;
    while (days >= (year % 4u == 0 ? 366u : 365u)) {
        days -= year % 4u == 0 ? 366u : 365u;
        ++year;
    }
    unsigned month = 1;
    while (days >= days_in_month(year, month)) {
        days -= days_in_month(year, month);
        ++month;
    }

    uint8_t control, power;
    if (!read_registers(0, &control, 1) || !read_registers(2, &power, 1))
        return PCF8523_IO_ERROR;
    uint8_t start[] = {0, (uint8_t)(control & ~(0x20u | 0x08u))};
    uint8_t battery[] = {2, (uint8_t)(power & ~0xe0u)};
    uint8_t date[] = {3, bcd(remainder % 60u), bcd(remainder / 60u % 60u),
                      bcd(remainder / 3600u), bcd(days + 1u), bcd(weekday),
                      bcd(month), bcd(year - 2000u)};
    if (!write_registers(start, sizeof start) ||
        !write_registers(date, sizeof date) ||
        !write_registers(battery, sizeof battery))
        return PCF8523_IO_ERROR;
    pcf8523_time_t verify;
    return pcf8523_read(&verify);
}
