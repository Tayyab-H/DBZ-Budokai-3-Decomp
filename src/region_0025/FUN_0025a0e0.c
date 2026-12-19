#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern M2C_UNK D_00470748;
extern u8 D_0058D4D0[0x10];
extern u8 D_0058D4E0[0x18];

void FUN_0025a0e0(void) {
    memset_001258f8(D_0058D4E0, 0, 0x18);
    memset_001258f8(D_0058D4D0, 0, 0x10);
    memset_001258f8(&D_00470748, 0, 8);
}
