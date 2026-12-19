#include "m2c_prelude.h"

extern M2C_UNK D_005BC9E0[];

s32 FUN_002ab1d0(s32 **arg0, u8 *arg1)
{
    u8 *input;
    s8 *p;
    f32 x, y, z, half;
    input = *(u8 **)(arg1 + 0x2C);
    x = *(f32 *)(input + 8);
    y = *(f32 *)(input + 4);
    z = *(f32 *)(input + 0);
    p = (s8 *)D_005BC9E0 + **arg0 * 0x1A0 + *(s32 *)(input + 0xC) * 0xD0;
    *(f32 *)(p + 0x80) = x;
    *(f32 *)(p + 0x84) = y;
    if (*(s32 *)(p + 0x14) & 1) {
        half = 0.5f * *(f32 *)(p + 0x50);
        *(f32 *)(p + 0x60) = *(f32 *)(p + 0x80) - half;
        *(f32 *)(p + 0x70) = *(f32 *)(p + 0x80) + half;
    } else {
        *(f32 *)(p + 0x60) = x;
        *(f32 *)(p + 0x70) = x + *(f32 *)(p + 0x50);
    }
    if (*(s32 *)(p + 0x14) & 2) {
        half = 0.5f * *(f32 *)(p + 0x54);
        *(f32 *)(p + 0x64) = *(f32 *)(p + 0x84) - half;
        *(f32 *)(p + 0x74) = *(f32 *)(p + 0x84) + half;
    } else {
        *(f32 *)(p + 0x64) = y;
        *(f32 *)(p + 0x74) = y + *(f32 *)(p + 0x54);
    }
    *(f32 *)(p + 0x68) = z;
    *(f32 *)(p + 0x78) = z;
    return 1;
}
