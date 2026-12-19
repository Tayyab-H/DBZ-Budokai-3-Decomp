#include "m2c_prelude.h"

s32 FUN_002a0d70();

s32 FUN_002a4860(u8 *arg0) {
    if (FUN_002a0d70() == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    return 3;
}
