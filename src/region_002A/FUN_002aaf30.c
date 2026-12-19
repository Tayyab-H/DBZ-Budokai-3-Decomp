#include "m2c_prelude.h"

void func_002AAD80(s32 **, u8 *);
extern f32 D_004708F0[2];
extern u8 D_005BC9E0[];

void FUN_002aaf30(s32 **arg0, u8 *arg1)
{
    s32 amount;
    s32 *temp_a2;
    u8 *temp_t1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    temp_t1 = *(u8 **)(arg1 + 0x2C);
    temp_v0 = D_005BC9E0 + **arg0 * 0x1A0 + *(s32 *)(temp_t1 + 0x14) * 0xD0;
    *(f32 *)(temp_v0 + 0x1C) = *(f32 *)(temp_t1 + 0x10);
    *(f32 *)(temp_v0 + 0xA0) = *(f32 *)(temp_t1 + 0xC);
    *(f32 *)(temp_v0 + 0xA4) = *(f32 *)(temp_t1 + 8);
    *(f32 *)(temp_v0 + 0xA8) = *(f32 *)(temp_t1 + 4);
    *(f32 *)(temp_v0 + 0xAC) = *(f32 *)(temp_t1 + 0);
    amount = (s32)*(f32 *)(temp_v0 + 0x1C);
    temp_v0_2 = *(u8 **)(arg1 + 0x38);
    temp_a2 = (s32 *)(temp_v0_2 + 0x68);
    if (*(s32 *)(temp_v0_2 + 0x6C) == 0) {
        *temp_a2 = amount + (s32)D_004708F0[**arg0];
    } else {
        *temp_a2 += amount;
    }
    temp_a2[1] = 1;
    *(void (**)(s32 **, u8 *))((u8 *)arg0 + 0x10) = func_002AAD80;
    func_002AAD80(arg0, arg1);
}
