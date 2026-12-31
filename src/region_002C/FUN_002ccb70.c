#include "m2c_prelude.h"
#include "render_node_graph.h"

typedef struct {
    u32 mask;
    s32 variant[3];
} GraphRow;
typedef struct {
    f32 value;
    s32 timeline_index;
    s32 graph_index;
} GraphVariant;
typedef struct {
    u8 pad00[0x14];
    const RenderGraphSourceNode **graphs;
    u8 pad18[4];
    void **timelines;
} GraphResources;
typedef struct {
    u8 pad00[0xE84];
    u8 *context;
    GraphResources *resources;
} GraphContext;
typedef struct {
    u32 reserved;
    RenderRecordNode *children[3];
    RenderRecordNode *tail;
} GraphOutput;
typedef struct {
    u8 pad00[0xC8];
    s32 row_index;
    u32 flags;
    s32 magnitude0, magnitude1, magnitude2, magnitude3;
    f32 total, current;
} GraphInput;
extern const GraphRow D_0046EFF0[];
extern const GraphVariant D_0046F0D0[];
extern GraphContext *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C;
void set_resource_translation_context(u8 *, s32);
void push_render_state_record(s32);
void pop_render_state_record(void);
void FUN_002cc840(void *, void *, s32);

void FUN_002ccb70(GraphOutput *out, GraphInput *input, s32 bank, s32 mode)
{
    GraphContext *context = D_0046FDFC;
    s32 index = input->row_index;
    s32 i = 0;
    u8 *cursor = (u8 *)out;
    const u8 *variants;
    s32 selector;
    u32 byte_offset;
    u8 *resource;
    RenderRecordNode *node;
    do {
        if (*(RenderRecordNode **)(cursor+4)) {
            collect_render_node_graph(*(RenderRecordNode **)(cursor+4), 1);
            *(RenderRecordNode **)(cursor+4) = 0;
        }
        ++i;
        cursor += 4;
    } while (i < 3);
    if (out->tail) {
        collect_render_node_graph(out->tail, 1);
        out->tail = 0;
    }
    resource = context->context;
    D_00470704 = resource;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x04010000);
    selector = bank & 1;
    i = 0;
    D_00470238 = 0;
    {
    s32 type;
    u8 *render_cursor = (u8 *)out;
    variants = (const u8 *)&D_0046EFF0[index];
    byte_offset = (u32)selector << 2;
    do {
        type = *(const s32 *)(variants+4);
        if (type != -1) {
            const GraphVariant *desc;
            s32 timeline, graph;
            push_render_state_record(0);
            *(RenderRecordNode **)(render_cursor+4) = build_render_node_from_source(*(const RenderGraphSourceNode **)((u8 *)(byte_offset + (u32)context->resources->graphs) + 0x28), (f32)i);
            node = *(RenderRecordNode **)(render_cursor+4);
            if (mode == 0) {
                node->link_2c = build_render_node_from_source(context->resources->graphs[12], 0.0f);
                node = node->link_2c;
            } else if (mode == 1) {
                node->link_2c = build_render_node_from_source(context->resources->graphs[13], 0.0f);
                node = node->link_2c;
            }
            if (type == 12) {
                node->link_2c = build_render_node_from_source(*(const RenderGraphSourceNode **)((u8 *)(byte_offset + (u32)context->resources->graphs) + 0x58), 0.0f);
                node = node->link_2c;
            } else {
                node->link_2c = build_render_node_from_source(*(const RenderGraphSourceNode **)((u8 *)(byte_offset + (u32)context->resources->graphs) + 0x38), D_0046F0D0[type].value);
            }
            desc = &D_0046F0D0[type];
            timeline = desc->timeline_index;
            node = node->link_2c;
            if (timeline != -1) {
                node->link_2c = acquire_render_record_node(context->resources->timelines[selector+timeline], 0.0f);
                node = node->link_2c;
            }
            graph = desc->graph_index;
            if (graph != -1) {
                f32 magnitude;
                s32 value;
                switch (type) {
                case 0: case 1:
                    value = input->magnitude0;
                    if (value < 0) value = (s32)(0u-(u32)value);
                    magnitude = (f32)value;
                    break;
                case 2: case 3: case 4:
                    value = input->magnitude1;
                    if (value < 0) value = (s32)(0u-(u32)value);
                    magnitude = (f32)value;
                    break;
                case 6: case 7:
                    value = input->magnitude2;
                    if (value < 0) value = (s32)(0u-(u32)value);
                    magnitude = (f32)value;
                    break;
                case 8: case 9:
                    value = input->magnitude3;
                    if (value < 0) value = (s32)(0u-(u32)value);
                    magnitude = (f32)value;
                    break;
                default:
                    magnitude = 0.0f;
                    break;
                }
                node->link_2c = build_render_node_from_source(context->resources->graphs[selector+graph], magnitude);
            }
            pop_render_state_record();
        }
        ++i;
        variants += 4;
        render_cursor += 4;
    } while (i < 3);
    }
    if ((input->flags & 0x20040000u) == 0) {
        RenderRecordNode **dest;
        f32 total, value;
        const RenderGraphSourceNode **graphs;
        push_render_state_record(0);
        if (mode == 0) {
            out->tail = build_render_node_from_source(context->resources->graphs[12], 0.0f);
            dest = &out->tail->link_2c;
        } else if (mode == 1) {
            out->tail = build_render_node_from_source(context->resources->graphs[13], 0.0f);
            dest = &out->tail->link_2c;
        } else {
            dest = &out->tail;
        }
        graphs = context->resources->graphs;
        total = input->total;
        if (total > 0.0f) value = 100.0f * (input->current / total);
        else value = 100.0f;
        *dest = build_render_node_from_source(*(const RenderGraphSourceNode **)((u8 *)(byte_offset + (u32)graphs) + 0x50), value);
        pop_render_state_record();
    }
    FUN_002cc840(out, input, mode);
}
