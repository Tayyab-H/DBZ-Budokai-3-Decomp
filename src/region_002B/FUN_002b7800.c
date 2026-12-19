#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph(s32, s32);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047090C;

void FUN_002b7800(u8 *arg0)
{
    u8 *context;
    s32 i;
    u8 *p;
    s32 j;
    s32 offset;
    s32 resource;
    context = D_0047090C;
    resource = *(s32 *)(context + 0xC);
    D_00470704 = resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00470238 = 0;
    i = 0;
    p = arg0;
    do {
        if (*(s32 *)(p + 0x10) != 0) {
            collect_render_node_graph(*(s32 *)(p + 0x10), 1);
            *(s32 *)(p + 0x10) = 0;
        }
        i++;
        p += 4;
    } while (i < 12);
    j = 0;
    offset = 0;
    p = arg0;
    do {
        *(s32 *)(p + 0x10) = acquire_render_record_node(
            *(s32 *)(*(u8 **)(*(u8 **)(context + 8) + 0x1C) + offset + 0x4C), 0.0f);
        j++;
        offset += 4;
        p += 4;
    } while (j < 2);
    if (*(s32 *)(arg0 + 0x48) != 0) {
        collect_render_node_graph(*(s32 *)(arg0 + 0x48), 1);
    }
    *(s32 *)(arg0 + 0x48) = build_render_node_from_source(
        *(s32 *)(*(u8 **)(*(u8 **)(context + 8) + 0x14) + 0xC), 0.0f);
    if (*(s32 *)(arg0 + 0x4C) != 0) {
        collect_render_node_graph(*(s32 *)(arg0 + 0x4C), 1);
    }
    *(s32 *)(arg0 + 0x4C) = build_render_node_from_source(
        *(s32 *)(*(u8 **)(*(u8 **)(context + 8) + 0x14) + 0x1C), 0.0f);
}
