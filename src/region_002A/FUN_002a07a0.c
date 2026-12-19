#include "m2c_prelude.h"


extern u8 *D_004708CC;

void FUN_002a07a0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(D_004708CC, s32 *, 0x58) + (arg1 * 0x30);
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(arg2)
        sqc2 vf1, 0(temp_v1)
    }
}
