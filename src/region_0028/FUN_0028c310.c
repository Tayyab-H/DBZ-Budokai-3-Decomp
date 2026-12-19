#include "m2c_prelude.h"
s32 FUN_001a25a0(s32, s32, void *, s32, s32);
extern M2C_UNK D_0046B940[];
extern s32 D_004704F8, D_004704FC, D_0047084C, D_00470878, D_00470898;
extern void FUN_0028bdb0();
extern void FUN_0028c250();
void FUN_0028c310(u8 *arg0)
{
    M2C_UNK *p;
    switch (D_004704F8) {
    case 2: goto check;
    case 3:
        if (D_004704FC < -10) {
            p = (&FUN_0028bdb0 == 0) ? 0 : &FUN_0028bdb0;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
            D_00470898 = 0;
            return;
        }
        break;
    default: return;
    }
check:
    if (FUN_001a25a0(D_0047084C, 0, D_0046B940, D_00470878, 0x3C4)) {
        p = (&FUN_0028bdb0 == 0) ? 0 : &FUN_0028bdb0;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
        D_00470898 = 0;
    } else {
        p = (&FUN_0028c250 == 0) ? 0 : &FUN_0028c250;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
    }
}
