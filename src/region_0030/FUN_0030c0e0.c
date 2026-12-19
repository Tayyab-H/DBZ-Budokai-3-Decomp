#include "m2c_prelude.h"
M2C_UNK collect_render_node_graph();
M2C_UNK enqueue_render_graph_record();

void FUN_0030c0e0(u8 *arg0)
{
    s32 nodes[3] = {0};
    s32 i;
    s32 j;
    s32 k;
    s32 *p;
    u8 *group;
    nodes[0] = *(s32 *)(arg0 + 0x5C);
    nodes[1] = *(s32 *)(arg0 + 0x64);
    nodes[2] = *(s32 *)(arg0 + 0x60);
    i = 0;
    p = nodes;
    do {
        if (*p != 0) collect_render_node_graph(*p, 1);
        i++;
        p++;
    } while (i < 3);
    j = 0;
    do {
        group = arg0 + 0x68;
        {
        s32 children[4] = {0};
        s32 n;
        children[0] = *(s32 *)(group + 4);
        children[1] = *(s32 *)(group + 8);
        children[2] = *(s32 *)(group + 0xC);
        children[3] = *(s32 *)(group + 0x10);
        n = 0;
        p = children;
        do {
            if (*p != 0) collect_render_node_graph(*p, 1);
            n++;
            p++;
        } while (n < 4);
        k = 0;
        do {
            if (*(s32 *)(group + 0x14) != 0)
                enqueue_render_graph_record(*(s32 *)(group + 0x14), 1);
            k++;
            group += 4;
        } while (k < 8);
        }
        j++;
        arg0 += 0x34;
    } while (j < 8);
}
