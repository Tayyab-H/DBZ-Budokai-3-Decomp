#include "m2c_prelude.h"

extern f32 D_003F0940[];

void lookup_phase_sine_cosine(u32 phase, f32 *sine, f32 *cosine)
{
    u32 sine_index;
    u32 cosine_index;
    u32 table_address;
    f32 sine_value;
    f32 cosine_value;

    table_address = (u32)D_003F0940;
    table_address |= 0x20000000u;
    sine_index = phase & 0x3fffu;
    cosine_index = 0x4000u - sine_index;
    if (phase & 0x4000u) {
        sine_index = 0x4000u - sine_index;
        cosine_index = 0x4000u - cosine_index;
    }
    sine_value = ((const f32 *)table_address)[sine_index];
    cosine_value = ((const f32 *)table_address)[cosine_index];
    if (phase & 0x8000u)
        sine_value = -sine_value;
    if ((phase + 0x4000u) & 0x8000u)
        cosine_value = -cosine_value;
    *sine = sine_value;
    *cosine = cosine_value;
}
