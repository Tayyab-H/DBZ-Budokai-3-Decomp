#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
typedef struct { s16 values[9]; } Indices;
extern Indices D_00456380;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
typedef struct { u8 pad[28]; s32 *records; } Root;
typedef struct SceneRenderObject { Root *root; s32 context; s32 unused; s32 nodes[12]; } Object;
void FUN_002c1160(Object *arg0)
{
    s32 *slots[9] = {0};
    Indices indices;
    s32 i;
    s32 context;
    s32 **slot;
    s16 *index;
    u8 *clear;
    u32 count;
    slots[0] = &arg0->nodes[0];
    slots[1] = &arg0->nodes[1];
    slots[2] = &arg0->nodes[2];
    slots[3] = &arg0->nodes[3];
    slots[4] = &arg0->nodes[4];
    slots[5] = &arg0->nodes[5];
    slots[6] = &arg0->nodes[8];
    slots[7] = &arg0->nodes[7];
    slots[8] = &arg0->nodes[9];
    indices = D_00456380;
    context = arg0->context;
    D_00470704 = context;
    D_0047070C = 0x2000; D_00470708 = 0;
    set_resource_translation_context(context, 0x2000);
    D_00470238 = 0;
    i = 0; slot = slots; index = indices.values;
    do {
        s32 value;
        if (**slot) collect_render_node_graph(**slot, 1);
        value = acquire_render_record_node(arg0->root->records[*index], 0.0f);
        i++; index++; **slot = value; slot++;
    } while (i < 9);
    context = arg0->context;
    D_00470704 = context;
    D_0047070C = 0x2000; D_00470708 = 0;
    set_resource_translation_context(context, 0x2000);
    D_00470238 = 0;
    if (arg0->nodes[10]) {
        collect_render_node_graph(arg0->nodes[10], 1);
        arg0->nodes[10] = acquire_render_record_node(arg0->root->records[32], 0.0f);
    }
    if (arg0->nodes[11]) {
        collect_render_node_graph(arg0->nodes[11], 1);
        arg0->nodes[11] = acquire_render_record_node(arg0->root->records[33], 0.0f);
    }
}
