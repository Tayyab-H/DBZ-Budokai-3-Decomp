#include "m2c_prelude.h"

M2C_UNK FUN_0020a7f0();
s32 create_ordered_resource_record_for_descriptor();
M2C_UNK memset_001258f8();
extern u8 D_005684C0[];
extern u8 D_005685C0[];
extern s32 D_005687C0[];

void FUN_0020aa20(s32 arg0, u8 *arg1)
{
    s32 temp_v1;
    u8 *temp_s1;
    u8 *temp_s0;
    FUN_0020a7f0();
    temp_s0 = D_005684C0 + (arg0 << 6);
    temp_s1 = D_005685C0 + (arg0 << 7);
    memset_001258f8(temp_s0, 0, 0x40);
    memset_001258f8(temp_s1, 0, 0x80);
    *(s32 *)(temp_s0 + 4) = 0x10005;
    *(s32 *)(temp_s1 + 4) = 0x20005;
    *(u8 **)(temp_s0 + 0x24) = temp_s1;
    *(f32 *)(temp_s0 + 0x30) = *(f32 *)(arg1 + 0x10);
    *(f32 *)(temp_s0 + 0x34) = *(f32 *)(arg1 + 8);
    *(f32 *)(temp_s0 + 0x38) = *(f32 *)(arg1 + 0xC);
    *(s32 *)(temp_s1 + 8) = (*(s32 *)(arg1 + 4) << 16) + *(s32 *)arg1;
    *(s128 *)(temp_s1 + 0x30) = *(s128 *)(arg1 + 0x20);
    *(s128 *)(temp_s1 + 0x40) = *(s128 *)(arg1 + 0x20);
    *(f32 *)(temp_s1 + 0x50) = *(f32 *)(arg1 + 0x14);
    *(f32 *)(temp_s1 + 0x54) = *(f32 *)(arg1 + 0x18);
    *(s32 *)(temp_s1 + 0x7C) = *(s32 *)(arg1 + 0x1C);
    temp_v1 = *(s32 *)arg1;
    switch (temp_v1) {
    case 0:
        *(f32 *)(temp_s1 + 0x58) = *(f32 *)(arg1 + 0x30);
        *(f32 *)(temp_s1 + 0x5C) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(temp_s1 + 0x60) = *(f32 *)(arg1 + 0x38);
        *(f32 *)(temp_s1 + 0x64) = *(f32 *)(arg1 + 0x3C);
        break;
    case 1:
        *(f32 *)(temp_s1 + 0x68) = *(f32 *)(arg1 + 0x30);
        *(f32 *)(temp_s1 + 0x6C) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(temp_s1 + 0x70) = *(f32 *)(arg1 + 0x38);
        *(f32 *)(temp_s1 + 0x74) = *(f32 *)(arg1 + 0x3C);
        *(f32 *)(temp_s1 + 0x78) = *(f32 *)(arg1 + 0x40);
        break;
    }
    D_005687C0[arg0] = create_ordered_resource_record_for_descriptor(temp_s0, 0x10002, 0);
}
