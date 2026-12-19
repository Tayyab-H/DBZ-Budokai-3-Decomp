#include "m2c_prelude.h"

M2C_UNK FUN_002ea4a0();
M2C_UNK collect_and_render_records_for_node();
s32 update_render_state_token_pair();
extern void *D_00470958;

void FUN_002eb0d0(void) {
    s32 temp_a0;
    s32 temp_s0;

    if (D_00470958 != NULL) {
        temp_s0 = update_render_state_token_pair(0, 0x30002);
        temp_a0 = M2C_FIELD(D_00470958, s32 *, 4);
        if (temp_a0 != 0) {
            collect_and_render_records_for_node(temp_a0);
        }
        FUN_002ea4a0();
        update_render_state_token_pair(0, temp_s0);
    }
}
