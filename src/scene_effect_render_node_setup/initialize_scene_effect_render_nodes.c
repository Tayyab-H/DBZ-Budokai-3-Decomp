#include "scene_effect_render_node_setup.h"
#include <stdint.h>
#include "render_node_graph.h"
#include "render_state_stack.h"
#include "resource_translation_context.h"
extern uint32_t D_00470704;
extern uint32_t D_0047070C;
extern uint32_t D_00470708;
extern uint32_t D_00470238;

void initialize_scene_effect_render_nodes(SceneEffectRenderContext *context)
{
    void **fields[7] = {0};
    int i;
    fields[0] = (void **)&context->scene_nodes_08_17[2];
    fields[1] = (void **)&context->scene_nodes_08_17[1];
    fields[2] = (void **)&context->scene_nodes_08_17[0];
    fields[3] = (void **)&context->scene_nodes_08_17[3];
    fields[4] = (void **)&context->scene_node_2c;
    fields[5] = (void **)&context->scene_node_24;
    fields[6] = (void **)&context->secondary_node;
    {
    int16_t initial_indices[7] = {11, 10, 1, 3, 5, 7, -1};
    uint32_t resource_header = context->resource_header;
    D_00470704 = resource_header;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context((const void *)(uintptr_t)resource_header, 0x1000);
    D_00470238 = 0;
    for (i = 0; i < 7; i++) {
        RenderRecordNode *previous = *(RenderRecordNode **)fields[i];
        if (previous != 0) collect_render_node_graph(previous, 1);
        if (initial_indices[i] != -1) {
            if (i < 2) {
                const uint8_t *owner = (const uint8_t *)(uintptr_t)context->track_owner;
                const uint32_t *table = *(const uint32_t **)(owner + 0x1c);
                *(RenderRecordNode **)fields[i] = acquire_render_record_node((void *)(uintptr_t)table[initial_indices[i]], 0.0f);
            } else {
                const uint8_t *owner = (const uint8_t *)(uintptr_t)context->track_owner;
                const uint32_t *table = *(const uint32_t **)(owner + 0x14);
                *(RenderRecordNode **)fields[i] = build_render_node_from_source((const RenderGraphSourceNode *)(uintptr_t)table[initial_indices[i]], 0.0f);
            }
        } else {
            *(RenderRecordNode **)fields[i] = 0;
        }
    }
    }
}
