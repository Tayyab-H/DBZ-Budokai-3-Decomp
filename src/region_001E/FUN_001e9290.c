#include "m2c_prelude.h"

s32 FUN_00235be0();

s32 FUN_001e9290(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1FF8) < 2) {
        return 0;
    }
    return FUN_00235be0();
}
