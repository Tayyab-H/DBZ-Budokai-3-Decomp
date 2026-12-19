#include "m2c_prelude.h"

M2C_UNK push_render_state_record();
M2C_UNK set_render_runtime_word_00470714();
extern s32 D_004708FC;
extern void FUN_002aefd0();

s32 FUN_002af040(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (1.0f + *M2C_FIELD(arg1, f32 **, 0x2C));
    set_render_runtime_word_00470714(D_004708FC);
    push_render_state_record(0);
    M2C_FIELD(arg0, void **, 0x10) = (void *) FUN_002aefd0;
    return 3;
}
