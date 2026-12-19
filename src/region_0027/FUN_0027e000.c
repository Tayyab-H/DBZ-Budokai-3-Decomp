#include "m2c_prelude.h"

extern u8 *D_00470810;

s32 FUN_0027e000(void) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(M2C_FIELD(D_00470810, u8 **, 0), s16 *, 4) == 3) && (M2C_FIELD(M2C_FIELD(D_00470810, u8 **, 4), s16 *, 4) == 3)) {
        var_v0 = 1;
    }
    return var_v0;
}
