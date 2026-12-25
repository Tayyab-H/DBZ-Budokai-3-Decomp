#include "m2c_prelude.h"

s32 FUN_002ad610(void *state, void *context);
extern f32 D_004708F0[2];

s32 FUN_002ad800(void *state, void *context)
{
    u8 *arg0 = state;
    u8 *arg1 = context;
    s32 amount;
    s32 *temp_a2;
    u8 *temp_a3;
    u8 *temp_v0;
    temp_a3 = *(u8 **)(arg1 + 0x2C);
    *(s8 *)(arg0 + 0x2A) = *(s32 *)(temp_a3 + 0x10);
    *(s32 *)(arg0 + 0x34) = ((*(s32 *)(temp_a3 + 0xC) + 1) << 16) | *(s32 *)(temp_a3 + 8);
    *(f32 *)(arg0 + 0x2C) = *(f32 *)(temp_a3 + 4) - *(f32 *)(arg0 + 0x38);
    *(f32 *)(arg0 + 0x30) = 1.0f + *(f32 *)temp_a3;
    *(s8 *)(arg0 + 0x2B) = 1;
    amount = (s32)(*(f32 *)(arg0 + 0x30) - *(f32 *)(arg0 + 0x2C));
    temp_v0 = *(u8 **)(arg1 + 0x38);
    temp_a2 = (s32 *)(temp_v0 + 0x68);
    if (*(s32 *)(temp_v0 + 0x6C) == 0) {
        *temp_a2 = amount + (s32)D_004708F0[**(s32 **)arg0];
    } else {
        *temp_a2 += amount;
    }
    temp_a2[1] = 1;
    *(s32 (**)(void *, void *))(arg0 + 0x10) = FUN_002ad610;
    return FUN_002ad610(arg0, arg1);
}
