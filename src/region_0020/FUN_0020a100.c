#include "m2c_prelude.h"

M2C_UNK FUN_0020a0f0();

s32 FUN_0020a100(u8 *arg0) {
    if (*arg0 == 0x21) {
        return 0;
    }
    FUN_0020a0f0();
    *arg0 = 0x21;
    return 1;
}
