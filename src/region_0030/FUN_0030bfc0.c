#include "m2c_prelude.h"

void advance_render_animation_node(s32 node, f32 step);
M2C_UNK collect_render_queue_records();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_state_record();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470994;

void FUN_0030bfc0(u8 *arg0)
{
    void *resource = D_00470994;
    s32 nodes[2] = {0};
    f32 state[22];
    s32 node;
    s32 i;
    s32 *p;
    s32 context;
    nodes[0] = *(s32 *)(arg0 + 0x5C);
    nodes[1] = *(s32 *)(arg0 + 0x60);
    context = *(s32 *)((u8 *)resource + 0xC);
    D_00470704 = context;
    D_0047070C = 0x4000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x4000);
    D_00470238 = 0;
    i = 0;
    p = nodes;
    do {
        node = *p;
        if (node != 0) {
            load_default_render_state_record(state);
            push_render_state_record(0);
            state[6] = 1.0f;
            state[5] = 1.0f;
            state[4] = 1.0f;
            update_render_state_record(state);
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
            pop_render_state_record();
        }
        i++;
        p++;
    } while (i < 2);
}
