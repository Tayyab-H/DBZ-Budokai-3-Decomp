#include "m2c_prelude.h"

M2C_UNK apply_quaternion_transform_to_vu_matrix();
M2C_UNK copy_vu_matrix_stack_top_or_load();
M2C_UNK func_1D53D0();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 *D_004705C0;
extern s32 D_004705D0;

void rebuild_motion_chain_matrices(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    u8 *var_s0;

    var_s0 = arg0;
    push_vu_register_state(0);
    do {
        temp_a0 = *D_004705C0;
        {  /* VU0 macro code */
            u8 *vu_ptr0 = (u8 *)(var_s0 + 0x10);
            asm {
                lqc2 vf1, 0(vu_ptr0)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
        }
        if (temp_a0 != 0) {
            transform_vectors_with_vu_matrix(temp_a0);
        } else {
            apply_quaternion_transform_to_vu_matrix(var_s0, 0);
        }
        temp_v0 = D_004705D0;
        /* VU0 macro code */
        asm {
            sqc2 vf28, 0(temp_v0)
            sqc2 vf29, 0x10(temp_v0)
            sqc2 vf30, 0x20(temp_v0)
            sqc2 vf31, 0x30(temp_v0)
        }
        D_004705C0 += 1;
        D_004705D0 = D_004705D0 + 0x40;
        temp_a0_2 = M2C_FIELD(var_s0, s32 *, 0x38);
        if (temp_a0_2 != 0) {
            func_1D53D0(temp_a0_2);
        }
        var_s0 = M2C_FIELD(var_s0, u8 **, 0x3C);
        copy_vu_matrix_stack_top_or_load(0);
    } while (var_s0 != NULL);
    pop_vu_register_states(1);
}
