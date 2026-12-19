#include "m2c_prelude.h"

M2C_UNK background_noop_hook_1f63b0();
extern void *D_00470570;
extern s32 D_0051CD2C[4];

void background_after_draw_callback(void) {
    s8 temp_a0;

    temp_a0 = M2C_FIELD(D_00470570, s8 *, 0x8975);
    if ((temp_a0 != 1) && (D_0051CD2C[0] & 1)) {
        background_noop_hook_1f63b0(temp_a0);
    }
}
