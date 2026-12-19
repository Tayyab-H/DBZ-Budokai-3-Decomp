#include "m2c_prelude.h"

extern f32 D_003F0940[];

void FUN_0012e890(u32 phase, f32 *sine, f32 *cosine)
{
    u32 sine_index;
    u32 cosine_index;
    u32 table_address;
    const f32 *table;

    table_address = (u32)D_003F0940;
    table_address |= 0x20000000u;
    sine_index = phase & 0x3fffu;
    cosine_index = 0x4000u - sine_index;
    if (phase & 0x4000u) {
        sine_index = 0x4000u - sine_index;
        cosine_index = 0x4000u - cosine_index;
    }

    table = (const f32 *)table_address;
    *sine = table[sine_index];
    *cosine = table[cosine_index];
    if (phase & 0x8000u)
        *sine = -*sine;
    if ((phase + 0x4000u) & 0x8000u)
        *cosine = -*cosine;
}
