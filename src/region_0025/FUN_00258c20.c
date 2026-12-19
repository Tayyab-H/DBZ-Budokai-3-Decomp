#include "m2c_prelude.h"

void collect_render_node_graph(s32, s32);
void retire_tcb_record(s32);
extern s32 D_0058D4E8[];

typedef struct {
    s32 pad0;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 arr[5];
    s32 a24;
    s32 a28;
} S;

void FUN_00258c20(u8 *arg0)
{
    s32 *p = (s32 *)(arg0 + 0x30);
    S *s = (S *)(*p + 0x30);
    s32 i;
    if (s != 0) {
        if (s->a4 != 0) collect_render_node_graph(s->a4, 1);
        s->a4 = 0;
        if (s->a8 != 0) collect_render_node_graph(s->a8, 1);
        s->a8 = 0;
        if (s->aC != 0) collect_render_node_graph(s->aC, 1);
        s->aC = 0;
        if (s->a24 != 0) collect_render_node_graph(s->a24, 1);
        s->a24 = 0;
        for (i = 0; i < 5; i++) {
            if (s->arr[i] != 0) collect_render_node_graph(s->arr[i], 1);
            s->arr[i] = 0;
        }
        if (s->a28 != 0) collect_render_node_graph(s->a28, 1);
        s->a28 = 0;
    }
    if (*p != 0) retire_tcb_record(*p);
    *p = 0;
    *D_0058D4E8 = 0;
}
