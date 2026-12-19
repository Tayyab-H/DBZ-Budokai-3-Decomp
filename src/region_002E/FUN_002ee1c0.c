#include "m2c_prelude.h"

void advance_render_animation_node(s32 node, f32 step);
void collect_render_queue_records(s32 node);
void load_default_render_state_record(void *record);
void pop_render_state_record(void);
void push_render_state_record(s32 index);
void set_resource_translation_context(s32 context, s32 flags);
void update_render_state_record(void *record);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002ee1c0(u8 *arg0)
{
    s32 nodes[6] = {0};
    f32 state[20];
    s32 node;
    s32 i;
    s32 *p;
    f32 alpha;
    s32 context;
    nodes[0] = *(s32 *)(arg0 + 0x5C);
    nodes[1] = *(s32 *)(arg0 + 0x60);
    nodes[2] = *(s32 *)(arg0 + 0x64);
    nodes[3] = *(s32 *)(arg0 + 0x68);
    nodes[4] = *(s32 *)(arg0 + 0x6C);
    nodes[5] = *(s32 *)(arg0 + 0x70);
    context = *(s32 *)(arg0 + 0x240);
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
            alpha = 1.0f;
            if (node == *(s32 *)(arg0 + 0x64) || node == *(s32 *)(arg0 + 0x6C)) {
                if (*(s16 *)(arg0 + 8) != 0) alpha = 0.5f;
            } else if (node == *(s32 *)(arg0 + 0x68) || node == *(s32 *)(arg0 + 0x70)) {
                if (*(s16 *)(arg0 + 8) == 0) alpha = 0.5f;
            }
            state[6] = alpha;
            state[5] = alpha;
            state[4] = alpha;
            update_render_state_record(state);
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
            pop_render_state_record();
        }
        i++;
        p++;
    } while (i < 6);
}
