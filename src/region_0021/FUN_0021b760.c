#include "m2c_prelude.h"

M2C_UNK pop_render_state_record();
M2C_UNK queue_zbuf_register_update();
M2C_UNK update_render_state_token_pair();
extern s32 D_00470688;

void FUN_0021b760(void) {
    pop_render_state_record();
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(2, D_00470688);
}
