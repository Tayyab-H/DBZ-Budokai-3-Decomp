#include "m2c_prelude.h"

M2C_UNK push_render_state_record();
M2C_UNK set_render_runtime_word_00470714();
extern s32 D_004708FC;

s32 FUN_002aefd0(u8 *arg0) {
    f32 temp_f1;

    set_render_runtime_word_00470714(D_004708FC);
    push_render_state_record(0);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x30) - 1.0f;
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    return 3;
}
