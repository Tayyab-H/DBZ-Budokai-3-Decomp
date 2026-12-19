#include "m2c_prelude.h"

s32 FUN_00290ae0(const char *, s32);
extern u8 *volatile D_005AA604[];

void FUN_002988d0(const char *name, s32 value)
{
    u32 index = FUN_00290ae0(name, value);
    if (index != (u32)-1) {
        /* This is the original 32-bit EE address calculation. */
        u32 scene = (u32)D_005AA604[0];
        *(s32 *)((u8 *)((index << 2) + scene) + 0x1080) = value;
    }
}
