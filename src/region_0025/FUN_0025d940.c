#include "m2c_prelude.h"

M2C_UNK FUN_0020de30();
extern void *D_0046FE4C;

s32 FUN_0025d940(void) {
    if (M2C_FIELD(D_0046FE4C, s16 *, 0x916) != 0) {
        FUN_0020de30();
        M2C_FIELD(D_0046FE4C, s16 *, 0x916) = 0;
    }
    return 1;
}
