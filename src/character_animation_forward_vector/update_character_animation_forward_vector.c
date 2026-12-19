#include "m2c_prelude.h"

M2C_UNK rotate_loaded_vu_matrix_about_y();
M2C_UNK save_vu_matrix_and_load_optional();

void update_character_animation_forward_vector(u8 *arg0) {
    u8 *temp_a0;

    save_vu_matrix_and_load_optional(M2C_FIELD(M2C_FIELD(arg0, u8 **, 0xB88), s32 *, 0x408) + (*M2C_FIELD(arg0, s16 **, 0xB8C) << 6));
    rotate_loaded_vu_matrix_about_y(M2C_FIELD(arg0, s32 *, 0x17A4));
    M2C_FIELD(arg0, s32 *, 0x120) = 0;
    M2C_FIELD(arg0, s32 *, 0x124) = 0;
    temp_a0 = arg0 + 0x120;
    M2C_FIELD(arg0, s32 *, 0x128) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0x3F800000;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(temp_a0)
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(temp_a0)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}
