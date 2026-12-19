#ifndef DBZB3_ASYNC_READ_RUNTIME_CONFIG_H
#define DBZB3_ASYNC_READ_RUNTIME_CONFIG_H

#include <stddef.h>
#include <stdint.h>

typedef struct AsyncReadRuntimeProfile {
    uint32_t defaults_00_bits[4];
    uint32_t defaults_10_bits[4];
    uint32_t word_20;
    uint32_t mode_24;
    uint32_t word_28;
    uint32_t reserved_2c;
} AsyncReadRuntimeProfile;

typedef struct AsyncReadRuntimeConfig {
    AsyncReadRuntimeProfile profile_00;
    AsyncReadRuntimeProfile profile_30;
    uint32_t ring_index_60;
    uint32_t unknown_64;
    uint32_t unknown_68;
    int16_t sequence_count_6c;
    uint8_t unknown_6e_to_7f[0x12];
} AsyncReadRuntimeConfig;

typedef char AsyncReadRuntimeProfile_size_is_0x30[
    (sizeof(AsyncReadRuntimeProfile) == 0x30u) ? 1 : -1];
typedef char AsyncReadRuntimeConfig_size_is_0x80[
    (sizeof(AsyncReadRuntimeConfig) == 0x80u) ? 1 : -1];
typedef char AsyncReadRuntimeConfig_index_offset_is_0x60[
    (offsetof(AsyncReadRuntimeConfig, ring_index_60) == 0x60u) ? 1 : -1];
typedef char AsyncReadRuntimeConfig_count_offset_is_0x6c[
    (offsetof(AsyncReadRuntimeConfig, sequence_count_6c) == 0x6cu) ? 1 : -1];

extern AsyncReadRuntimeConfig * volatile
    g_async_read_runtime_config_pointer_0046fdf8;

void *clear_async_read_runtime_config(void);
void *initialize_async_read_runtime_config_defaults(void);

#endif
