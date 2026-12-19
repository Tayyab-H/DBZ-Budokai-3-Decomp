#include "m2c_prelude.h"

extern void *D_0046FE4C;

s32 FUN_0025f6c0(void *arg0, void *arg1) {
    if (*M2C_FIELD(arg1, s32 **, 0x2C) != 0) {
        M2C_FIELD(D_0046FE4C, s16 *, 0x91A) = 1;
    } else {
        M2C_FIELD(D_0046FE4C, s16 *, 0x91A) = 0;
    }
    return 1;
}
