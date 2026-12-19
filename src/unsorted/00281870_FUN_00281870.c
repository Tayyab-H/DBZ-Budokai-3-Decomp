#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;

typedef struct RowData {
    s16 slots[5][2];
} RowData;

typedef union Rows {
    s16 indices[5][2];
    RowData packed;
    s128 alignment;
} Rows;

typedef struct TimelineBank {
    u8 pad0[0x1c];
    void **timeline;
} TimelineBank;

typedef struct SceneOwner {
    u8 pad0[8];
    TimelineBank *bank;
    u8 *resource;
} SceneOwner;

typedef struct RendererInput {
    u8 pad0[4];
    s8 choice;
    u8 pad5[0xf];
    RenderRecordNode *first;
    RenderRecordNode *second;
    RenderRecordNode *third;
    u8 pad20[0x10];
    RenderRecordNode *fourth;
    RenderRecordNode *fifth;
    RenderRecordNode *last;
} RendererInput;

extern const RowData D_00453460;
extern SceneOwner *D_0047081C;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern RenderRecordNode *acquire_render_record_node(void *, f32);

void FUN_00281870(void *args)
{
    RendererInput *input = args;
    SceneOwner *owner = D_0047081C;
    Rows local;
    s32 choice;
    s32 offset;
    u8 *resource;

    local.packed = D_00453460;
    choice = input->choice;
    resource = owner->resource;
    D_00470704 = resource;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x6000);
    D_00470238 = 0;

    if (input->first != 0)
        collect_render_node_graph((CollectRenderNode *)input->first, 1);
    offset = (s16)choice * 2;
    input->first = acquire_render_record_node(owner->bank->timeline[*(s16 *)((u8 *)local.indices[0] + offset)], 0.0f);
    if (input->second != 0) {
        collect_render_node_graph((CollectRenderNode *)input->second, 1);
        input->second = acquire_render_record_node(owner->bank->timeline[*(s16 *)((u8 *)local.indices[1] + offset)], 0.0f);
    }
    if (input->third != 0) {
        collect_render_node_graph((CollectRenderNode *)input->third, 1);
        input->third = acquire_render_record_node(owner->bank->timeline[*(s16 *)((u8 *)local.indices[2] + offset)], 0.0f);
    }
    if (input->fourth != 0) {
        collect_render_node_graph((CollectRenderNode *)input->fourth, 1);
        input->fourth = acquire_render_record_node(owner->bank->timeline[*(s16 *)((u8 *)local.indices[3] + offset)], 0.0f);
    }
    if (input->fifth != 0) {
        collect_render_node_graph((CollectRenderNode *)input->fifth, 1);
        input->fifth = acquire_render_record_node(owner->bank->timeline[*(s16 *)((u8 *)local.indices[4] + offset)], 0.0f);
    }
    if (input->last != 0) {
        collect_render_node_graph((CollectRenderNode *)input->last, 1);
        input->last = 0;
    }
}
