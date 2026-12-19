#include "m2c_prelude.h"

void transform_vectors_with_vu_matrix(const f32 matrix[4][4])
{
    /* VU0 macro code */
    asm {
        lqc2 vf1,0x0(matrix)
        lqc2 vf2,0x10(matrix)
        lqc2 vf3,0x20(matrix)
        lqc2 vf4,0x30(matrix)
        vmulax.xyzw ACC,vf28,vf1
        vmadday.xyzw ACC,vf29,vf1
        vmaddaz.xyzw ACC,vf30,vf1
        vmaddw.xyzw vf5,vf31,vf1
        vmulax.xyzw ACC,vf28,vf2
        vmadday.xyzw ACC,vf29,vf2
        vmaddaz.xyzw ACC,vf30,vf2
        vmaddw.xyzw vf6,vf31,vf2
        vmulax.xyzw ACC,vf28,vf3
        vmadday.xyzw ACC,vf29,vf3
        vmaddaz.xyzw ACC,vf30,vf3
        vmaddw.xyzw vf7,vf31,vf3
        vmulax.xyzw ACC,vf28,vf4
        vmadday.xyzw ACC,vf29,vf4
        vmaddaz.xyzw ACC,vf30,vf4
        vmaddw.xyzw vf31,vf31,vf4
        vmove.xyzw vf28,vf5
        vmove.xyzw vf29,vf6
    }
    /* VU0 macro code */
    asm {
        vmove.xyzw vf30,vf7
    }
}
