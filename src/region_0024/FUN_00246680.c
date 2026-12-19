#include "m2c_prelude.h"
M2C_UNK FUN_00245da0();
M2C_UNK FUN_00248910();
M2C_UNK FUN_002529b0();
s32 evaluate_character_resource_selector();
extern s32 D_0046FE4C;

void FUN_00246680(s32 arg0, u8 **arg1)
{
    u8 *var_s1;
    u8 *temp_s0;
    if (((arg0 >= 200) && (arg0 < 300)) ||
        ((arg0 >= 400) && (arg0 < 500))) {
        var_s1 = *(u8 **)(*arg1 + 0x1354);
        temp_s0 = (u8 *)(D_0046FE4C + *(s32 *)(var_s1 + 0x1350) * 0x480) + 0x10;
    } else {
        var_s1 = *arg1;
        temp_s0 = (u8 *)(D_0046FE4C + *(s32 *)(var_s1 + 0x1350) * 0x480) + 0x10;
    }
    if (*(s32 *)(temp_s0 + 0x14) == -1) {
        *(s32 *)(temp_s0 + 0x14) = *(s32 *)(var_s1 + 0xB70);
        if ((u32)(arg0 - 300) <= 2U || arg0 == 303) {
            *(s32 *)(temp_s0 + 0x38) = *(s32 *)(var_s1 + 0xB70);
        }
        *(s16 *)(temp_s0 + 0x2A) = evaluate_character_resource_selector(var_s1, *(s16 *)(var_s1 + 0x1A58)) - 1;
        if (*(s16 *)(temp_s0 + 0x2A) < 0) {
            *(s16 *)(temp_s0 + 0x2A) = 0;
        }
    }
    if (arg0 < 4 || arg0 >= 350) {
        FUN_002529b0(arg0, var_s1, 0);
    } else if (arg0 >= 4 && arg0 < 300) {
        FUN_00248910(arg0, var_s1);
    } else {
        FUN_00245da0(arg0, arg1);
    }
}
