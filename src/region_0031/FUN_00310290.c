#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_00310290(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
    }
    temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    release_pool_block(temp_s0);
    retire_tcb_record(arg0);
}
