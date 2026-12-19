#include "m2c_prelude.h"

M2C_UNK FUN_0020de30();
M2C_UNK FUN_00248c60();
M2C_UNK FUN_00252b00();
M2C_UNK FUN_0025be20();
M2C_UNK FUN_002ca3f0();
M2C_UNK memset_001258f8();
extern void *D_0046FE4C;
extern u8 D_0058CAA0[0x9B0];

void FUN_00247280(void) {
    if (M2C_FIELD(D_0046FE4C, s16 *, 0x916) != 0) {
        FUN_0020de30();
        M2C_FIELD(D_0046FE4C, s16 *, 0x916) = 0;
    }
    memset_001258f8(D_0058CAA0, 0, 0x9B0);
    FUN_00248c60();
    FUN_00252b00();
    FUN_0025be20();
    FUN_002ca3f0();
}
