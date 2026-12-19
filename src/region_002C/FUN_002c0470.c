#include "m2c_prelude.h"

void FUN_002c0470(u32 arg0, s32 arg1) {
    {  /* VU0 macro code */
        u8 *vu_ptr0 = (u8 *)(arg0 + 0x30);
        vu_ptr0 = (u8 *)(vu_ptr0 + 0x20);
        asm {
        lqc2 vf1, 0(arg1)
            sqc2 vf1, 0(vu_ptr0)
        }
    }
}
