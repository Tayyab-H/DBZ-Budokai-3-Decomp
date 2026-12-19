#include "m2c_prelude.h"
typedef struct S {
    s32 a0, a4, a8, aC, a10, a14;
    s32 arr18[2];
    s32 arr20[2][2];
    s32 arr30[2];
} S;
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern s32 D_0058D4EC[];
void FUN_00257e30(u8 *arg0)
{
    s32 *p = (s32 *)(arg0 + 0x30);
    s32 raw = *p;
    S *s = (S *)(raw + 0x30);
    s32 i, j;
    if (raw != 0) {
        if (s->a4 != 0) collect_render_node_graph(s->a4, 1);
        s->a4 = 0;
        if (s->a8 != 0) collect_render_node_graph(s->a8, 1);
        s->a8 = 0;
        if (s->a14 != 0) collect_render_node_graph(s->a14, 1);
        s->a14 = 0;
        if (s->a10 != 0) collect_render_node_graph(s->a10, 1);
        s->a10 = 0;
        if (s->aC != 0) collect_render_node_graph(s->aC, 1);
        s->aC = 0;
        for (i = 0; i < 2; i++) {
            if (s->arr30[i] != 0) collect_render_node_graph(s->arr30[i], 1);
            s->arr30[i] = 0;
            if (s->arr18[i] != 0) collect_render_node_graph(s->arr18[i], 1);
            s->arr18[i] = 0;
            for (j = 0; j < 2; j++) {
                if (s->arr20[i][j] != 0) collect_render_node_graph(s->arr20[i][j], 1);
                s->arr20[i][j] = 0;
            }
        }
        retire_tcb_record(*p);
        *p = 0;
    }
    *D_0058D4EC = 0;
}
