#include "m2c_prelude.h"

M2C_UNK FUN_0020e070();

s32 FUN_0025db00(void *arg0, void *arg1) {
    f32 sp20[4];

    FUN_0020e070(*M2C_FIELD(arg1, s32 **, 0x2C), sp20);
    M2C_FIELD(arg1, f32 *, 0x40) = sp20[0];
    return 1;
}
