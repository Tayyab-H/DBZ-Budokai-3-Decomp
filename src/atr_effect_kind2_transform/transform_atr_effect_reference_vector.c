#include "m2c_prelude.h"

M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_vectors_with_vu_matrix();

void transform_atr_effect_reference_vector(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u8 sp50[64];

    save_vu_matrix_and_load_optional(arg2);
    transform_vectors_with_vu_matrix(M2C_FIELD(M2C_FIELD(arg2, u8 **, 0xB88), s32 *, 0x408) + (arg3 << 6));
    {  /* VU0 macro code */
        u8 *vu_ptr0 = (u8 *)(&sp50);
        asm {
            sqc2 vf28, 0(vu_ptr0)
            sqc2 vf29, 0x10(vu_ptr0)
            sqc2 vf30, 0x20(vu_ptr0)
            sqc2 vf31, 0x30(vu_ptr0)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    push_vu_register_state(0);
    transform_vectors_with_vu_matrix(&sp50);
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(arg1)
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddaz.xyzw acc, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(arg0)
    }
    pop_vu_register_states(1);
}
