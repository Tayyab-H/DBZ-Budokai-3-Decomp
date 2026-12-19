#include "results_panel_task.h"

extern void FUN_00258310(PanelTask *);
extern void FUN_00257ce0(PanelRenderTask *);

void FUN_002587f0(PanelTask *task)
{
    PanelAssets *assets = D_0046FDFC;
    PanelState *state = &task->state;
    PanelNodes *nodes = &state->render_task->nodes;
    s32 paused;
    RenderNode *node;
    PanelRenderTask *render_task;
    PanelResources *bank;
    s32 scale;
    u32 index;

    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused)
        return;

    state->time += D_00470710;
    {
        f32 start = state->result_duration - 60.0f;
        if (!(state->time < start)) {
            f32 time = state->time - start;
            s32 i;
            u8 *cursor;
            if (!(start < 0.0f))
                time = state->time - 60.0f;
            activate_panel_resources(assets);
            set_render_record_value((Node *)nodes->primary, 1, time);
            FUN_002543b0(state);
            update_render_animation_node((RenderRecordNode *)nodes->primary);

            i = 0;
            cursor = (u8 *)nodes;
            do {
                node = *(RenderNode **)(cursor + 0x30);
                if (node)
                    advance_render_animation_node((RenderRecordNode *)node, 1.0f);
                ++i;
                cursor += 4;
            } while (i < 2);
        }
    }

    if (state->time < state->result_duration)
        return;

    state->phase = 1;
    state->time = 0.0f;
    task->step = FUN_00258310 == 0 ? 0 : FUN_00258310;
    render_task = state->render_task;
    render_task->step = FUN_00257ce0 == 0 ? 0 : FUN_00257ce0;

    collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
    nodes->primary = 0;
    node = nodes->result;
    if (node)
        collect_render_node_graph((CollectRenderNode *)node, 1);
    nodes->result = 0;
    node = nodes->transition;
    if (node)
        collect_render_node_graph((CollectRenderNode *)node, 1);
    nodes->transition = 0;

    activate_panel_resources(assets);
    scale = find_character_animation_scale_key_index(state->characters[0]);
    nodes->primary = build_render_node_from_source(assets->resources->sources[0x5B + (scale & 1)], 0.0f);
    set_render_record_value((Node *)nodes->primary, 1, 0.0f);
    FUN_002543b0(state);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    node = nodes->side_nodes[0];
    if (node)
        collect_render_node_graph((CollectRenderNode *)node, 1);
    nodes->side_nodes[0] = 0;
    scale = find_character_animation_scale_key_index(state->characters[0]);
    bank = assets->resources;
    index = (scale & 1) + 0x28;
    nodes->side_nodes[0] = build_render_node_from_source(bank->sources[index], 0.0f);

    node = nodes->side_nodes[1];
    if (node)
        collect_render_node_graph((CollectRenderNode *)node, 1);
    nodes->side_nodes[1] = 0;
    scale = find_character_animation_scale_key_index(state->characters[1]);
    bank = assets->resources;
    index = (scale & 1) + 0x2A;
    nodes->side_nodes[1] = build_render_node_from_source(bank->sources[index], 0.0f);
}
