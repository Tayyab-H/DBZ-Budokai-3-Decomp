#include "m2c_prelude.h"

s32 FUN_002a1020();

s32 FUN_002a3e10(u8 *arg0, u8 *arg1) {
    if (FUN_002a1020(*M2C_FIELD(arg1, s32 **, 0x2C)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    return 3;
}
