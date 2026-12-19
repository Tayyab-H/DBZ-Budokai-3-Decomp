#include "m2c_prelude.h"
void FUN_002667d0(void *);
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;

void FUN_00266cd0(u8 *arg0)
{
    s32 i;
    u8 *p;
    s32 a;
    a = *(s32 *)(arg0 + 4);
    D_00470704 = a;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x1000);
    D_00470238 = 0;
    *(s32 *)(arg0 + 0x10) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[0], 0.0f);
    i = 0;
    p = arg0;
    do {
        *(s32 *)(p + 0x14) = acquire_render_record_node(*(s32 *)((u8 *)*(s32 **)(*(u8 **)arg0 + 0x1C) + ((s32)((u32)i + 0x1D) * 4)), 0.0f);
        i++;
        p += 4;
    } while (i < 12);
    a = *(s32 *)(arg0 + 4);
    D_00470704 = a;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x1000);
    D_00470238 = 0;
    *(s32 *)(arg0 + 0x44) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[1], 0.0f);
    *(s32 *)(arg0 + 0x48) = build_render_node_from_source((*(s32 **)(*(u8 **)arg0 + 0x14))[2], 0.0f);
    a = *(s32 *)(arg0 + 4);
    D_00470704 = a;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x1000);
    D_00470238 = 0;
    a = *(s32 *)(arg0 + 0x4C);
    if (a) collect_render_node_graph(a, 1);
    *(s32 *)(arg0 + 0x4C) = acquire_render_record_node((*(s32 **)(*(u8 **)arg0 + 0x1C))[0xA4/4], 0.0f);
    a = *(s32 *)(arg0 + 0x50);
    if (a) collect_render_node_graph(a, 1);
    *(s32 *)(arg0 + 0x50) = acquire_render_record_node((*(s32 **)(*(u8 **)arg0 + 0x1C))[0xB0/4], 0.0f);
    a = *(s32 *)(arg0 + 4);
    D_00470704 = a;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x1000);
    D_00470238 = 0;
    a = *(s32 *)(arg0 + 0x80);
    if (a) collect_render_node_graph(a, 1);
    *(s32 *)(arg0 + 0x80) = acquire_render_record_node((*(s32 **)(*(u8 **)arg0 + 0x1C))[0xFC/4], 0.0f);
    a = *(s32 *)(arg0 + 0x84);
    if (a) collect_render_node_graph(a, 1);
    *(s32 *)(arg0 + 0x84) = acquire_render_record_node((*(s32 **)(*(u8 **)arg0 + 0x1C))[0x108/4], 0.0f);
    FUN_002667d0(arg0);
}
