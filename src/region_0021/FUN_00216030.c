#include "m2c_prelude.h"

extern void *D_0046FDCC;
extern void *D_0046FDD0;

s32 FUN_00216030(void) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(D_0046FDD0, s32 *, 0x1A0) != 0) || (M2C_FIELD(D_0046FDD0, s32 *, 0x1A4) != 0) || (M2C_FIELD(D_0046FDCC, s32 *, 0x8C) != 0) || (M2C_FIELD(D_0046FDD0, s32 *, 0x1A8) != 0)) {
        var_v0 = 1;
    }
    return var_v0;
}
