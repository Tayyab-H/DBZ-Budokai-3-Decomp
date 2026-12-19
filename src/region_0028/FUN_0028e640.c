#include "m2c_prelude.h"

s32 FUN_0022bf80(u8 *);
u8 *acquire_render_record_node(s32, f32);
void advance_render_animation_node(u8 *, f32);
u8 *build_render_node_from_source(s32, f32);
void collect_render_node_graph(u8 *, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;

void FUN_0028e640(u8 *arg0)
{
    u8 *state;
    u8 *node;
    u8 *params;
    u8 *record;
    s32 a, b;
    s16 index;
    state = arg0 + 0x30;
    b = *(s32 *)(arg0 + 0x38);
    node = **(u8 ***)(arg0 + 0x3C);
    a = *(s32 *)(arg0 + 0x34);
    D_00470704 = a;
    D_0047070C = b;
    D_00470708 = 0;
    set_resource_translation_context(a, b);
    D_00470238 = 0;
loop:
    advance_render_animation_node(node, 1.0f);
    if (FUN_0022bf80(node) == 0xFF && *(s16 *)(state + 2) != -1) {
        collect_render_node_graph(node, 1);
        index = *(s16 *)(state + 2);
        if (index & 0x8000) {
            node = build_render_node_from_source((*(s32 **)(*(u8 **)(state + 0x18) + 0x14))[index & 0x7FFF], 0.0f);
        } else {
            node = acquire_render_record_node((*(s32 **)(*(u8 **)(state + 0x18) + 0x1C))[index], 0.0f);
        }
        **(u8 ***)(state + 0xC) = node;
        *(s16 *)(state + 2) = -1;
        goto loop;
    }
    params = *(u8 **)(state + 0x10);
    if (params != 0) {
        *(s16 *)(*(u8 **)(node + 0x30) + 0x18) = *(s32 *)params;
        if (!(*(u16 *)state & 2)) {
            record = *(u8 **)(node + 0x30);
            *(f32 *)(record + 0x40) = *(f32 *)(params + 0x10);
            *(f32 *)(record + 0x44) = *(f32 *)(params + 0x14);
            *(f32 *)(record + 0x48) = *(f32 *)(params + 0x18);
            *(f32 *)(record + 0x4C) = *(f32 *)(params + 0x1C);
        }
    }
}
