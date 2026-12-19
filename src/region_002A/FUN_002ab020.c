#include "m2c_prelude.h"

extern M2C_UNK D_005BC9E0[];

s32 FUN_002ab020(s32 **arg0, u8 *arg1)
{
    f32 temp_f1;
    f32 temp_f1_2;
    u8 *temp_v0;
    u8 *temp_v1;
    s8 *new_var;
    temp_v1 = *(u8 **)(arg1 + 0x2C);
    temp_v0 = *(s32 *)(temp_v1 + 4) * 0xD0 + ((s8 *)D_005BC9E0 + **arg0 * 0x1A0);
    new_var = (s8 *)temp_v0;
    *(s32 *)(new_var + 0x14) = *(s32 *)temp_v1;
    if (*(s32 *)(new_var + 0x14) & 1) {
        temp_f1 = 0.5f * (1.0f + *(f32 *)(new_var + 0x50));
        *(f32 *)(new_var + 0x60) = *(f32 *)(new_var + 0x80) - temp_f1;
        *(f32 *)(new_var + 0x70) = *(f32 *)(new_var + 0x80) + temp_f1;
    } else {
        *(f32 *)(new_var + 0x70) = *(f32 *)(new_var + 0x60) + *(f32 *)(new_var + 0x50);
    }
    if (*(s32 *)(new_var + 0x14) & 2) {
        temp_f1_2 = 0.5f * (1.0f + *(f32 *)(new_var + 0x54));
        *(f32 *)(new_var + 0x64) = *(f32 *)(new_var + 0x84) - temp_f1_2;
        *(f32 *)(new_var + 0x74) = *(f32 *)(new_var + 0x84) + temp_f1_2;
    } else {
        *(f32 *)(new_var + 0x74) = *(f32 *)(new_var + 0x64) + *(f32 *)(new_var + 0x54);
    }
    if (*(s32 *)(new_var + 0x14) & 4) {
        *(s32 *)(new_var + 0x10) = *(s32 *)(new_var + 0x10) | 0x800;
    } else {
        *(s32 *)(new_var + 0x10) = *(s32 *)(new_var + 0x10) & ~0x800;
    }
    if (*(s32 *)(new_var + 0x14) & 8) {
        *(s32 *)(new_var + 0x10) = *(s32 *)(new_var + 0x10) | 0x1000;
    } else {
        *(s32 *)(new_var + 0x10) = *(s32 *)(new_var + 0x10) & ~0x1000;
    }
    if (*(s32 *)(new_var + 0x14) & 0x10) {
        *(s64 *)(new_var + 0xC0) = 0x48;
    } else {
        *(s64 *)(new_var + 0xC0) = 0x44;
    }
    if (*(s32 *)(new_var + 0x14) & 0x20) {
        *(s64 *)(new_var + 0xC8) = 5;
    } else {
        *(s64 *)(new_var + 0xC8) = 0;
    }
    return 1;
}
