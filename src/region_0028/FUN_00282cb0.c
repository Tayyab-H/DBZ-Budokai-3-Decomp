#include "m2c_prelude.h"
extern u8 *D_004706CC;
void FUN_00282cb0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    f32 width, height;
    s32 *table;
    table = (s32 *)*(s32 *)(arg1 + 0x14);
    table = (s32 *)((u8 *)table + (s32)arg1);
    arg1 += table[arg2 - *(s32 *)(arg1 + 0x18)];
    width = (f32)*(s16 *)(arg1 + 0x10);
    height = (f32)*(s16 *)(arg1 + 0x12);
    if (arg3 & 1) {
        *(f32 *)(arg0 + 0x34) = 0.0f;
        *(f32 *)(arg0 + 0x3C) = height * *(f32 *)(D_004706CC + 0x3C);
    } else if (arg3 & 2) {
        *(f32 *)(arg0 + 0x34) = -height * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x34) = (-height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = (height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
    }
    if (arg3 & 8) {
        *(f32 *)(arg0 + 0x30) = 0.0f;
        *(f32 *)(arg0 + 0x38) = width * *(f32 *)(D_004706CC + 0x38);
    } else if (arg3 & 0x10) {
        *(f32 *)(arg0 + 0x30) = -width * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x30) = (-width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = (width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
    }
    *(s32 *)(arg0 + 0x40) = 0;
    *(s32 *)(arg0 + 0x44) = 0;
    *(f32 *)(arg0 + 0x48) = width;
    *(f32 *)(arg0 + 0x4C) = height;
}
