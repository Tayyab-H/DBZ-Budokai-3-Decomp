#include "m2c_prelude.h"

s32 FUN_001a5130(u8 *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((arg1 >= 0) && (arg1 < M2C_FIELD(arg0, s32 *, 0x10))) {
        var_v0 = M2C_FIELD(arg0, s32 *, 0x14) + (arg1 * 0x10);
    }
    return var_v0;
}
