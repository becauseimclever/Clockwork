#include "config.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "hardware/flash.h"
#include "hardware/regs/addressmap.h"
#include "pico/flash.h"
#include "pico/platform.h"

#define CONFIG_MAGIC 0x43574b31u
#define CONFIG_VERSION 1u
#define CONFIG_SLOTS 2u
#define CONFIG_FLASH_OFFSET (PICO_FLASH_SIZE_BYTES - CONFIG_SLOTS * FLASH_SECTOR_SIZE)

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t generation;
    clock_config_t config;
    uint32_t crc;
} config_record_t;

typedef struct {
    uint32_t offset;
    uint8_t bytes[FLASH_PAGE_SIZE * 2];
} write_context_t;

_Static_assert(sizeof(config_record_t) <= FLASH_PAGE_SIZE * 2, "configuration too large");
extern char __flash_binary_end;

static uint32_t crc32(const void *data, size_t length)
{
    const uint8_t *bytes = data;
    uint32_t crc = UINT32_MAX;
    for (size_t i = 0; i < length; ++i) {
        crc ^= bytes[i];
        for (unsigned j = 0; j < 8; ++j) {
            crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
        }
    }
    return ~crc;
}

static bool read_slot(unsigned slot, config_record_t *record)
{
    const void *address = (const void *)(XIP_BASE + CONFIG_FLASH_OFFSET + slot * FLASH_SECTOR_SIZE);
    memcpy(record, address, sizeof(*record));
    return record->magic == CONFIG_MAGIC && record->version == CONFIG_VERSION &&
           record->crc == crc32(record, offsetof(config_record_t, crc)) &&
           config_validate(&record->config);
}

static int latest_slot(config_record_t *record)
{
    config_record_t first, second;
    bool a = read_slot(0, &first);
    bool b = read_slot(1, &second);
    if (!a && !b) return -1;
    if (b && (!a || (int32_t)(second.generation - first.generation) > 0)) {
        *record = second;
        return 1;
    }
    *record = first;
    return 0;
}

bool config_load(clock_config_t *config)
{
    config_record_t record;
    if (config == NULL || latest_slot(&record) < 0) return false;
    *config = record.config;
    return true;
}

static void write_flash(void *parameter)
{
    write_context_t *context = parameter;
    flash_range_erase(context->offset, FLASH_SECTOR_SIZE);
    flash_range_program(context->offset, context->bytes, sizeof(context->bytes));
}

bool config_save(const clock_config_t *config)
{
    if (!config_validate(config) ||
        (uintptr_t)&__flash_binary_end > XIP_BASE + CONFIG_FLASH_OFFSET) {
        printf("Configuration invalid or flash storage overlaps firmware.\n");
        return false;
    }
    config_record_t previous;
    int current = latest_slot(&previous);
    config_record_t record = {0};
    record.magic = CONFIG_MAGIC;
    record.version = CONFIG_VERSION;
    record.generation = current < 0 ? 1u : previous.generation + 1u;
    record.config = *config;
    record.crc = crc32(&record, offsetof(config_record_t, crc));
    write_context_t context;
    context.offset = CONFIG_FLASH_OFFSET + (current == 0 ? 1u : 0u) * FLASH_SECTOR_SIZE;
    memset(context.bytes, 0xff, sizeof(context.bytes));
    memcpy(context.bytes, &record, sizeof(record));
    if (flash_safe_execute(write_flash, &context, 1000) != PICO_OK) {
        printf("Configuration flash write failed.\n");
        return false;
    }
    config_record_t verify;
    if (!read_slot((context.offset - CONFIG_FLASH_OFFSET) / FLASH_SECTOR_SIZE, &verify) ||
        verify.generation != record.generation) {
        printf("Configuration flash verification failed.\n");
        return false;
    }
    return true;
}
