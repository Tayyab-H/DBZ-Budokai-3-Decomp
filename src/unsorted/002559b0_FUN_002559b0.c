#include "results_panel_task.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef unsigned __int128 Block;
typedef struct { Block b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
void push_render_state_record(const RenderStateRecord *);

void pop_render_state_record(void);

void FUN_002559b0(PanelTask *task)
{
    PanelAssets *assets = D_0046FDFC;
    PanelState *state = &task->state;
    PanelNodes *nodes = &state->render_task->nodes;
    s32 paused;
    s32 scale;
    PanelRenderTask *render_task;
    RenderNode *prior;
    PanelResources *resources;
    s32 key;
    u32 primary_index;

    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused != 0)
        return;

    state->time += D_00470710;
    activate_panel_resources(assets);
    set_render_record_value((Node *)nodes->primary, 1, state->time);
    FUN_002543b0(state);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    {
        s32 side = 0;
        do {
            s32 bit = side == 0 ? 1 : 2;
            push_render_state_record(0);
            advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[side], 1.0f);
            pop_render_state_record();
            scale = find_character_animation_scale_key_index(state->characters[side]);
            if (!(state->active_flags & bit)) {
                switch (state->side_flags[side] & 0xF) {
                    case 1:
                        if (!(state->used_flags & 1)) {
                            state->side_flags[side] = 1;
                            state->active_flags |= (u16)bit;
                        }
                        break;
                    case 2:
                        if (!(state->used_flags & 2)) {
                            state->side_flags[side] = 2;
                            state->active_flags |= (u16)bit;
                        }
                        break;
                    case 4:
                        if (!(state->used_flags & 4)) {
                            state->side_flags[side] = 4;
                            state->active_flags |= (u16)bit;
                        }
                        break;
                    case 8:
                        if (!(state->used_flags & 8)) {
                            state->side_flags[side] = 8;
                            state->active_flags |= (u16)bit;
                        }
                        break;
                    default:
                        state->side_flags[side] = 0;
                        break;
                }
                if (state->active_flags & bit) {
                    s32 source_index;
                    RenderNode *old;
                    if (side == 0)
                        source_index = (scale & 1) + 0x2C;
                    else
                        source_index = (scale & 1) + 0x2E;
                    old = nodes->side_nodes[side];
                    if (old != 0)
                        collect_render_node_graph((CollectRenderNode *)old, 1);
                    nodes->side_nodes[side] = 0;
                    push_render_state_record(0);
                    nodes->side_nodes[side] = build_render_node_from_source(assets->resources->sources[source_index], 0.0f);
                    pop_render_state_record();
                    FUN_001e9b00(1, 0x2E, 0, 0, 0.0f, 1.0f);
                }
            }
            ++side;
        } while (side < 2);
    }

    if (state->time < state->duration)
        return;
    state->phase = 5;
    state->time = 0.0f;
    state->used_flags |= state->side_flags[0];
    state->round_flags[0][state->round_slot] = state->side_flags[0];
    state->round_flags[1][state->round_slot] = state->side_flags[1];
    task->step = FUN_00254db0 == 0 ? 0 : FUN_00254db0;
    render_task = state->render_task;
    render_task->step = FUN_00254650 == 0 ? 0 : FUN_00254650;

    prior = nodes->primary;
    if (prior != 0)
        collect_render_node_graph((CollectRenderNode *)prior, 1);
    nodes->primary = 0;
    activate_panel_resources(assets);
    key = find_character_animation_scale_key_index(state->characters[0]);
    resources = assets->resources;
    primary_index = (key & 1) + 0x30;
    nodes->primary = build_render_node_from_source(resources->sources[primary_index], 0.0f);
    set_render_record_value((Node *)nodes->primary, 1, 0.0f);
    FUN_002543b0(state);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    {
        s32 side = 0;
        do {
            scale = find_character_animation_scale_key_index(state->characters[side]);
            if (state->side_flags[side] == 0) {
                s32 source_index;
                RenderNode *old;
                if (side == 0)
                    source_index = (scale & 1) + 0x2C;
                else
                    source_index = (scale & 1) + 0x2E;
                old = nodes->side_nodes[side];
                if (old != 0)
                    collect_render_node_graph((CollectRenderNode *)old, 1);
                nodes->side_nodes[side] = 0;
                push_render_state_record(0);
                nodes->side_nodes[side] = build_render_node_from_source(assets->resources->sources[source_index], 0.0f);
                pop_render_state_record();
            }
            ++side;
        } while (side < 2);
    }
}
