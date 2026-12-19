#include "m2c_prelude.h"
M2C_UNK collect_render_node_graph();
M2C_UNK enqueue_render_graph_record();

void FUN_002ee5c0(u8 *arg0)
{
    s32 nodes[8] = {0};
    s32 i;
    s32 j;
    s32 k;
    s32 *p;
    u8 *group;
    nodes[0] = *(s32 *)(arg0 + 0x5C);
    nodes[1] = *(s32 *)(arg0 + 0x60);
    nodes[2] = *(s32 *)(arg0 + 0x78);
    nodes[3] = *(s32 *)(arg0 + 0x74);
    nodes[4] = *(s32 *)(arg0 + 0x64);
    nodes[5] = *(s32 *)(arg0 + 0x68);
    nodes[6] = *(s32 *)(arg0 + 0x6C);
    nodes[7] = *(s32 *)(arg0 + 0x70);
    i = 0;
    p = nodes;
    do {
        if (*p != 0) collect_render_node_graph(*p, 1);
        i++;
        p++;
    } while (i < 8);
    j = 0;
    do {
        group = arg0 + 0x7C;
        {
        s32 children[5] = {0};
        s32 n;
        children[0] = *(s32 *)(group + 4);
        children[1] = *(s32 *)(group + 8);
        children[2] = *(s32 *)(group + 0xC);
        children[3] = *(s32 *)(group + 0x10);
        children[4] = *(s32 *)(group + 0x14);
        n = 0;
        p = children;
        do {
            if (*p != 0) collect_render_node_graph(*p, 1);
            n++;
            p++;
        } while (n < 5);
        k = 0;
        do {
            if (*(s32 *)(group + 0x18) != 0)
                enqueue_render_graph_record(*(s32 *)(group + 0x18), 1);
            k++;
            group += 4;
        } while (k < 8);
        }
        j++;
        arg0 += 0x38;
    } while (j < 8);
}
