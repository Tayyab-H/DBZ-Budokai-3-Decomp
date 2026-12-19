#include "m2c_prelude.h"

void compose_matrix_into_vu_matrix(const f32 matrix[4][4])
{
    /* VU0 macro code */
    asm {
        lqc2 vf1,0x0(matrix)
        lqc2 vf2,0x10(matrix)
        lqc2 vf3,0x20(matrix)
        lqc2 vf4,0x30(matrix)
        vmulax.xyzw ACC,vf1,vf28
        vmadday.xyzw ACC,vf2,vf28
        vmaddaz.xyzw ACC,vf3,vf28
        vmaddw.xyzw vf5,vf4,vf28
        vmulax.xyzw ACC,vf1,vf29
        vmadday.xyzw ACC,vf2,vf29
        vmaddaz.xyzw ACC,vf3,vf29
        vmaddw.xyzw vf6,vf4,vf29
        vmulax.xyzw ACC,vf1,vf30
        vmadday.xyzw ACC,vf2,vf30
        vmaddaz.xyzw ACC,vf3,vf30
        vmaddw.xyzw vf7,vf4,vf30
        vmulax.xyzw ACC,vf1,vf31
        vmadday.xyzw ACC,vf2,vf31
        vmaddaz.xyzw ACC,vf3,vf31
        vmaddw.xyzw vf31,vf4,vf31
        vmove.xyzw vf28,vf5
        vmove.xyzw vf29,vf6
    }
    /* VU0 macro code */
    asm {
        vmove.xyzw vf30,vf7
    }
}
