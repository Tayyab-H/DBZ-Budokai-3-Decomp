#include "m2c_prelude.h"

s32 allocate_pool_block();
M2C_UNK memset_001258f8();
s32 register_tcb();
extern M2C_UNK D_0046B720[];
extern M2C_UNK D_0046B730[];
extern s32 D_00470030;
extern s32 D_00470034;
extern u8 *D_00470818;
extern void FUN_002802e0();

void FUN_002805b0(s64 arg0, s32 arg1)
{
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s64 var_s2;
    u8 *temp_s0;
    u8 *temp_s0_2;
    var_s2 = arg0;
    var_s1 = arg1;
    temp_s0 = D_00470818;
    temp_v0 = register_tcb(&FUN_002802e0, 0, 0x2000, 8, 2, D_0046B720);
    *(s32 *)(temp_s0 + 0x14) = temp_v0;
    temp_s0_2 = (u8 *)(temp_v0 + 0x30);
    temp_v0_2 = allocate_pool_block(0x48, 0, D_0046B730, 0xA1);
    *(s32 *)(temp_s0_2 + 8) = temp_v0_2;
    memset_001258f8(temp_v0_2, 0, 0x48);
    if ((s8)var_s2 == -1) {
        var_s2 = *(s8 *)&D_00470030;
    }
    if ((s8)var_s1 == -1) {
        var_s1 = *(s8 *)&D_00470034;
    }
    D_00470030 = (s8)var_s2;
    D_00470034 = (s8)var_s1;
    *(s8 *)(temp_s0_2 + 4) = (s8)var_s2;
    *(s8 *)(temp_s0_2 + 5) = (s8)var_s1;
}
