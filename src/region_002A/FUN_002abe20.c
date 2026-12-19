#include "m2c_prelude.h"

extern s32 D_00470328;

s32 FUN_002abe20(void *arg0) {
    if (D_00470328 != 0) {
        M2C_FIELD(arg0, s32 (**)(void *), 0x10) = FUN_002abe20;
        return 3;
    }
    M2C_FIELD(arg0, s32 (**)(void *), 0x10) = NULL;
    return 1;
}
