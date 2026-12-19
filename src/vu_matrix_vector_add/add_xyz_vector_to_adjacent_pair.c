#include "m2c_prelude.h"

void add_xyz_vector_to_adjacent_pair(s32 arg0, s32 arg1) {
    s32 temp_v1;

    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(arg0)
        lqc2 vf2, 0(arg1)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(arg0)
    }
    temp_v1 = arg0 + 0x10;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(temp_v1)
        lqc2 vf2, 0(arg1)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(temp_v1)
    }
}
