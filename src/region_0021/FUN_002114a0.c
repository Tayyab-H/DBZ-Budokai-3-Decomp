#include "m2c_prelude.h"

void FUN_0020d290(u8 *, u8 *, s32, float);
void save_vu_matrix_and_load_optional(u8 *);
extern s32 D_00470570;
extern s8 D_00568C90[];

void FUN_002114a0(u8 *arg0)
{
    u8 *temp_s1 = arg0 + 0x20;
    u8 *temp_a1 = (u8 *)(D_00470570 + *(s16 *)(arg0 + 0x1C) * 0x2020 + 0x830);
    u8 *temp_s0 = (u8 *)D_00568C90 + *(s16 *)(arg0 + 0x66) * 0x2140;
    if (*(s32 *)(arg0 + 0x4C) & 0x40) {
        FUN_0020d290(temp_s0, *(u8 **)(temp_a1 + 0x1354), *(s32 *)(temp_s1 + 0x3C), *(float *)(temp_s0 + 0x18));
    } else {
        FUN_0020d290(temp_s0, temp_a1, *(s32 *)(temp_s1 + 0x3C), *(float *)(temp_s0 + 0x18));
    }
    temp_s1 = (u8 *)D_00568C90 + *(s16 *)(temp_s1 + 0x46) * 0x2140 + 0x40;
    save_vu_matrix_and_load_optional(temp_s1);
    /* VU0 macro code */
    asm {
        lqc2 vf31, 0(temp_s0)
        sqc2 vf28, 0(temp_s1)
        sqc2 vf29, 0x10(temp_s1)
        sqc2 vf30, 0x20(temp_s1)
        sqc2 vf31, 0x30(temp_s1)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}
