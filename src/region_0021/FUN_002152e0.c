#include "m2c_prelude.h"

void FUN_002152e0(void *arg0) {
    s32 temp_v1;

    M2C_FIELD(arg0, s32 *, 8) = -1;
    temp_v1 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_v1 > 0) {
        ((M2C_UNK (*)()) temp_v1)();
    }
}
