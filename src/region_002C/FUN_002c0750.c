#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void FUN_002c0750(u8 *arg0)
{
    s32 *nodes[4] = {0};
    s32 i;
    s32 k;
    s32 j;
    s32 **p;
    u8 *q;

    nodes[0] = (s32 *)(arg0 + 0xC);
    nodes[1] = (s32 *)(arg0 + 0x10);
    nodes[2] = (s32 *)(arg0 + 0x2C);
    nodes[3] = (s32 *)(arg0 + 0x14);
    i = 0;
    p = nodes;
    do {
        if (**p != 0) {
            collect_render_node_graph(**p, 1);
            **p = 0;
        }
        i++;
        p++;
    } while (i < 4);
    k = 0;
    do {
        j = 0;
        q = arg0;
        do {
            if (*(s32 *)(q + 0x3C) != 0) {
                collect_render_node_graph(*(s32 *)(q + 0x3C), 1);
                *(s32 *)(q + 0x3C) = 0;
            }
            j++;
            q += 4;
        } while (j < 3);
        k++;
        arg0 += 0xC;
    } while (k < 8);
}
