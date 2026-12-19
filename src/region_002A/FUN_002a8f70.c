#include "m2c_prelude.h"

extern void *D_004708D0;

s32 FUN_002a8f70(void) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(D_004708D0, s32 *, 0x10) == 1) {
        var_v0 = 1;
    }
    return var_v0;
}
