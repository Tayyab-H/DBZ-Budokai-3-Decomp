#include "async_read_runtime_config.h"

#include <string.h>

/* Target 0x0021B070. Clear the 0x80-byte state selected by the async-read
 * runtime's global context pointer and return memset's destination. */
void *clear_async_read_runtime_config(void)
{
    return memset(g_async_read_runtime_config_pointer_0046fdf8, 0, 0x80u);
}

/* Target 0x0021B080. Reset the state, then install defaults in its two
 * adjacent 0x30-byte profiles. The remaining state bytes stay zero. */
void *initialize_async_read_runtime_config_defaults(void)
{
    volatile AsyncReadRuntimeProfile *profile;
    void *result = memset(g_async_read_runtime_config_pointer_0046fdf8,
                          0, 0x80u);

    profile = &g_async_read_runtime_config_pointer_0046fdf8->profile_00;
    profile->defaults_10_bits[0] = UINT32_C(0x41200000);
    profile->defaults_10_bits[1] = UINT32_C(0x40e00000);
    profile->defaults_10_bits[2] = UINT32_C(0x40000000);
    profile->defaults_10_bits[3] = UINT32_C(0x3f333333);
    profile->word_20 = 0;
    profile->defaults_00_bits[0] = UINT32_C(0x3f800000);
    profile->defaults_00_bits[1] = UINT32_C(0x3f800000);
    profile->defaults_00_bits[2] = UINT32_C(0x3f000000);
    profile->defaults_00_bits[3] = UINT32_C(0x3f800000);
    profile->mode_24 = 3;
    profile->word_28 = 0;

    profile = &g_async_read_runtime_config_pointer_0046fdf8->profile_30;
    profile->defaults_10_bits[0] = UINT32_C(0x41200000);
    profile->defaults_10_bits[1] = UINT32_C(0x40e00000);
    profile->defaults_10_bits[2] = UINT32_C(0x40000000);
    profile->defaults_10_bits[3] = UINT32_C(0x3f333333);
    profile->word_20 = 0;
    profile->defaults_00_bits[0] = UINT32_C(0x3f800000);
    profile->defaults_00_bits[1] = UINT32_C(0x3f800000);
    profile->defaults_00_bits[2] = UINT32_C(0x3f000000);
    profile->defaults_00_bits[3] = UINT32_C(0x3f800000);
    profile->mode_24 = 3;
    profile->word_28 = 0;

    return result;
}
