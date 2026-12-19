#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK enqueue_render_graph_record();

void FUN_002ee100(void *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 var_s1;
    u8 *var_s0;
    u8 *var_s2;
    unsigned int offset;
    var_s2 = arg0;
    var_s1 = 0;
    var_s0 = var_s2;
    do {
        temp_a0 = *(s32 *)(var_s0 + 0x18);
        if (temp_a0 != 0) {
            offset = 0x18;
            enqueue_render_graph_record(temp_a0, 1);
            *(s32 *)(var_s0 + offset) = 0;
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 8);
    temp_a0_2 = *(s32 *)(var_s2 + 4);
    if (temp_a0_2 != 0) {
        offset = 4;
        collect_render_node_graph(temp_a0_2, 1);
        *(s32 *)(var_s2 + offset) = 0;
    }
    var_s1 = 0;
    var_s0 = var_s2;
    do {
        temp_a0_3 = *(s32 *)(var_s0 + 8);
        if (temp_a0_3 != 0) {
            offset = 8;
            collect_render_node_graph(temp_a0_3, 1);
            *(s32 *)(var_s0 + offset) = 0;
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 3);
    temp_a0_4 = *(s32 *)(var_s2 + 0x14);
    if (temp_a0_4 != 0) {
        offset = 0x14;
        collect_render_node_graph(temp_a0_4, 1);
        *(s32 *)(var_s2 + offset) = 0;
    }
}
