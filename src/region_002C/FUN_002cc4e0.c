#include "m2c_prelude.h"

M2C_UNK FUN_002eb290();
M2C_UNK memset_001258f8();
extern s32 D_0047091C;

void FUN_002cc4e0(void) {
    if (D_0047091C != 0) {
        FUN_002eb290();
        memset_001258f8(D_0047091C, 0, 0x40);
        D_0047091C = 0;
    }
}
