#include "m2c_prelude.h"

M2C_UNK FUN_0028eb40();
M2C_UNK FUN_002bd140();
extern void *D_00470910;

void FUN_002bd3a0(s32 arg0) {
    s16 temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(D_00470910, void **, 4), s16 *, 4);
    if (temp_a1 == 3) {
        if (M2C_FIELD(D_00470910, s32 *, 0x284) != 0) {
            FUN_0028eb40(arg0, 0xA, FUN_002bd140, 0);
            return;
        }
        FUN_002bd140(arg0, temp_a1, D_00470910);
    }
}
