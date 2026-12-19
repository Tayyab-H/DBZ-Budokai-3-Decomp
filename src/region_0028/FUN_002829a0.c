#include "m2c_prelude.h"

M2C_UNK FUN_002b5210();
M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_002829a0(u8 *arg0)
{
    u8 *temp_s2 = *(u8 **)(arg0 + 0x30);
    s32 nodes[11] = {0};
    s32 i;
    s32 *p;

    nodes[0] = *(s32 *)(temp_s2 + 0x14);
    nodes[1] = *(s32 *)(temp_s2 + 0x18);
    nodes[2] = *(s32 *)(temp_s2 + 0x1C);
    nodes[3] = *(s32 *)(temp_s2 + 0x20);
    nodes[4] = *(s32 *)(temp_s2 + 0x24);
    nodes[5] = *(s32 *)(temp_s2 + 0x28);
    nodes[6] = *(s32 *)(temp_s2 + 0x2C);
    nodes[7] = *(s32 *)(temp_s2 + 0x30);
    nodes[8] = *(s32 *)(temp_s2 + 0x34);
    nodes[9] = *(s32 *)(temp_s2 + 0x38);
    nodes[10] = *(s32 *)(temp_s2 + 0x3C);
    i = 0;
    p = nodes;
    do {
        if (*p != 0) {
            collect_render_node_graph(*p, 1);
        }
        i++;
        p++;
    } while (i < 11);
    i = 0;
    p = (s32 *)temp_s2;
    do {
        if (p[16] != 0) {
            collect_render_node_graph(p[16], 1);
        }
        i++;
        p++;
    } while (i < 7);
    release_pool_block(temp_s2);
    retire_tcb_record(arg0);
    FUN_002b5210();
}
