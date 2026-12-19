#include "m2c_prelude.h"

M2C_UNK flush_render_queue_records();
M2C_UNK queue_zbuf_register_update();
s32 update_render_state_token_pair();

void FUN_0028ea80(void) {
    s32 temp_s0;

    temp_s0 = update_render_state_token_pair(0, 0x3040A);
    queue_zbuf_register_update(2, 1);
    flush_render_queue_records();
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(0, temp_s0);
}
