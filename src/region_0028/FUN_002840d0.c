#include "m2c_prelude.h"

extern u8 *D_00470824;

s32 FUN_002840d0(void) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = M2C_FIELD(D_00470824, s32 *, 0xC);
    var_v0 = 1;
    if ((temp_a0 != 0) && (temp_a0 != 0xF1B30)) {
        var_v0 = 0;
    }
    return var_v0;
}
