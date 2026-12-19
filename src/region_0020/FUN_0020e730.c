#include "m2c_prelude.h"

extern u8 D_00568C90[];
void save_vu_matrix_and_load_optional(void *);
void transform_vectors_with_vu_matrix(void *);

void FUN_0020e730(s32 arg0, void *arg1, s32 arg2)
{
    u8 *temp_s2;
    u8 *temp_v1;
    temp_v1 = D_00568C90;
    temp_s2 = temp_v1 + arg0 * 0x2140;
    arg0 = (s32)temp_s2;
    save_vu_matrix_and_load_optional(*(void **)((u8 *)arg1 + 0x568));
    transform_vectors_with_vu_matrix(*(u8 **)((u8 *)*(void **)((u8 *)arg1 + 0x538) + 0x408) + (arg2 << 6));
    temp_v1 = (u8 *)arg0 + 0x40;
    /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v1)
sqc2 vf29, 0x10(temp_v1)
sqc2 vf30, 0x20(temp_v1)
sqc2 vf31, 0x30(temp_v1)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}
