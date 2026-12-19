#include "m2c_prelude.h"

extern s32 D_0046FE4C;

void FUN_00247080(s32 arg0) {
    s32 temp_v1;

    temp_v1 = D_0046FE4C;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(arg0)
        sqc2 vf1, 0(temp_v1)
    }
}
