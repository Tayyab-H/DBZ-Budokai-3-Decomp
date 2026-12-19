#include "m2c_prelude.h"
s32 FUN_001a25a0(s32, s32, void *, s32, s32);
extern M2C_UNK D_0046B920[];
extern s32 D_004704F8, D_0047084C, D_0047087C, D_00470898;
extern void FUN_0028bdb0();
extern void FUN_0028c0f0();
void FUN_0028c250(u8 *arg0)
{
    M2C_UNK *p;
    switch (D_004704F8) {
    case 2: goto two;
    case 3:
        p = (&FUN_0028bdb0 == 0) ? 0 : &FUN_0028bdb0;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
        D_00470898 = 0;
        break;
    default: return;
    two:
        if (FUN_001a25a0(D_0047084C, 0, D_0046B920, D_0047087C, 0xBC4A)) {
            p = (&FUN_0028bdb0 == 0) ? 0 : &FUN_0028bdb0;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
            D_00470898 = 0;
        } else {
            p = (&FUN_0028c0f0 == 0) ? 0 : &FUN_0028c0f0;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
        }
        break;
    }
done:
    return;
}
