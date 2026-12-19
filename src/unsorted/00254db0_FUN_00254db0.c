#include "results_panel_task.h"

s32 FUN_0021c460(s32);
extern PanelTask *D_0058D4F4 __attribute__((section(".data")));


static inline s32 read_result(void)
{
    PanelTask *result = D_0058D4F4;
    PanelState *state;
    u16 a, b;
    if (result == 0)
        return -2;
    state = &result->state;
    if (state->phase == 1)
        return -1;
    b = state->side_flags[1];
    if (b == 0)
        return 1;
    a = state->side_flags[0];
    if (a == b || a == 0)
        return 0;
    return 1;
}

void FUN_00254db0(PanelTask *task)
{
    PanelState *state = &task->state;
    PanelAssets *assets = D_0046FDFC;
    PanelNodes *nodes = &state->render_task->nodes;
    PanelRenderTask *render_task;
    s32 paused;
    s32 side;
    s32 scale;
    s32 slot;
    s32 variant;
    f32 frame;
    RenderNode *node;
    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused != 0)
        return;
    activate_panel_resources(assets);
    switch (state->phase) {
        case 4:
            state->time += D_00470710;
            frame = state->exit_duration - state->time;
            if (frame <= 20.0f) {
                set_render_record_value((Node *)nodes->primary, 1, 20.0f - frame);
                FUN_002543b0(state);
                update_render_animation_node((RenderRecordNode *)nodes->primary);
            }
            if (!(state->time < state->exit_duration)) {
                state->phase = 1;
                state->time = 0.0f;
                state->round_slot++;
                task->step = FUN_002559b0 == 0 ? 0 : FUN_002559b0;
                render_task = state->render_task;
                render_task->step = FUN_00254970 == 0 ? 0 : FUN_00254970;
                node = nodes->primary;
                if (node != 0)
                    collect_render_node_graph((CollectRenderNode *)node, 1);
                nodes->primary = 0;
                node = nodes->result;
                if (node != 0)
                    collect_render_node_graph((CollectRenderNode *)node, 1);
                nodes->result = 0;
                node = nodes->transition;
                if (node != 0)
                    collect_render_node_graph((CollectRenderNode *)node, 1);
                nodes->transition = 0;
                activate_panel_resources(assets);
                scale = find_character_animation_scale_key_index(state->characters[0]);
                nodes->primary = build_render_node_from_source(assets->resources->sources[(scale & 1) + 0x26], 0.0f);
                set_render_record_value((Node *)nodes->primary, 1, 0.0f);
                FUN_002543b0(state);
                update_render_animation_node((RenderRecordNode *)nodes->primary);
                node = nodes->side_nodes[0];
                if (node != 0)
                    collect_render_node_graph((CollectRenderNode *)node, 1);
                nodes->side_nodes[0] = 0;
                scale = find_character_animation_scale_key_index(state->characters[0]);
                {
                    PanelResources *bank = assets->resources;
                    u32 slot_index = (scale & 1) + 0x28;
                    nodes->side_nodes[0] = build_render_node_from_source(bank->sources[slot_index], 0.0f);
                }
                node = nodes->side_nodes[1];
                if (node != 0)
                    collect_render_node_graph((CollectRenderNode *)node, 1);
                nodes->side_nodes[1] = 0;
                scale = find_character_animation_scale_key_index(state->characters[1]);
                {
                    PanelResources *bank = assets->resources;
                    u32 slot_index = (scale & 1) + 0x2A;
                    nodes->side_nodes[1] = build_render_node_from_source(bank->sources[slot_index], 0.0f);
                }
            }
            /* The phase 4 animation also updates the currently shown round. */
        case 3:
            side = 0;
            do {
                find_character_animation_scale_key_index(state->characters[side]);
                slot = state->round_slot;
                switch (state->round_flags[side][slot]) {
                    case 1: frame = 1.0f; break;
                    case 2: frame = 2.0f; break;
                    case 4: frame = 4.0f; break;
                    case 8: frame = 3.0f; break;
                    default: frame = 0.0f; break;
                }
                if (slot < 2) {
                    node = nodes->round_markers[side][slot];
                    if (node != 0) {
                        set_render_record_value((Node *)node, 0, node->frame + D_00470710);
                        set_render_record_value((Node *)nodes->round_markers[side][state->round_slot]->child, 0, frame - 1.0f);
                        update_render_animation_node((RenderRecordNode *)nodes->round_markers[side][state->round_slot]);
                    }
                }
                ++side;
            } while (side < 2);
            break;

        case 5:
            state->time += D_00470710;
            advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[0], 1.0f);
            advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[1], 1.0f);
            if (state->time < state->result_duration)
                break;
            state->phase = 2;
            state->time = 0.0f;
            task->step = FUN_00255610 == 0 ? 0 : FUN_00255610;
            render_task = state->render_task;
            render_task->step = FUN_002547a0 == 0 ? 0 : FUN_002547a0;
            {
                s32 clearing_side = 0;
                do {
                    collect_render_node_graph((CollectRenderNode *)nodes->side_nodes[clearing_side], 1);
                    nodes->side_nodes[clearing_side] = 0;
                    ++clearing_side;
                } while (clearing_side < 2);
            }
            collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
            nodes->primary = 0;
            scale = find_character_animation_scale_key_index(state->characters[0]);
            if (read_result() == 1) {
                FUN_001e9b00(1, 0x2F, 0, 0, 0.0f, 1.0f);
                variant = find_character_animation_scale_key_index(state->characters[0]);
                nodes->primary = build_render_node_from_source(assets->resources->sources[(variant & 1) + 0x32], 0.0f);
                set_render_record_value((Node *)nodes->primary, 1, 0.0f);
                FUN_002543b0(state);
                update_render_animation_node((RenderRecordNode *)nodes->primary);
                variant = FUN_0021c460(state->characters[0]);
                if (variant == -1)
                    variant = 2;
                nodes->result = build_render_node_from_source(assets->resources->sources[variant + (scale * 3 + 0x45)], 0.0f);
            } else {
                FUN_001e9b00(1, 0x30, 0, 0, 0.0f, 1.0f);
                state->alternate_result = 1;
                variant = find_character_animation_scale_key_index(state->characters[1]);
                nodes->primary = build_render_node_from_source(assets->resources->sources[(variant & 1) + 0x34], 0.0f);
                set_render_record_value((Node *)nodes->primary, 1, 0.0f);
                FUN_002543b0(state);
                update_render_animation_node((RenderRecordNode *)nodes->primary);
                variant = FUN_0021c460(state->characters[1]);
                if (variant == -1)
                    variant = 2;
                nodes->result = build_render_node_from_source(assets->resources->sources[variant + (scale * 3 + 0x4B)], 0.0f);
            }

            switch (state->round_flags[0][state->round_slot]) {
                case 1:
                    collect_render_node_graph((CollectRenderNode *)nodes->selector_1, 1);
                    nodes->selector_1 = 0;
                    break;
                case 2:
                    collect_render_node_graph((CollectRenderNode *)nodes->selector_2, 1);
                    nodes->selector_2 = 0;
                    break;
                case 4:
                    collect_render_node_graph((CollectRenderNode *)nodes->selector_4, 1);
                    nodes->selector_4 = 0;
                    break;
                case 8:
                    collect_render_node_graph((CollectRenderNode *)nodes->selector_8, 1);
                    nodes->selector_8 = 0;
                    break;
            }
            if (state->round_slot < 2) {
                scale = find_character_animation_scale_key_index(state->characters[0]);
                slot = state->round_slot;
                if (state->round_flags[0][slot] != 0) {
                    if (slot == 1 && nodes->round_markers[0][0] != 0) {
                        node = nodes->round_markers[0][0];
                        frame = node->child->frame;
                        collect_render_node_graph((CollectRenderNode *)node, 1);
                        nodes->round_markers[0][0] = 0;
                        nodes->round_markers[0][0] = build_render_node_from_source(assets->resources->sources[2 * (scale & 1) + 0x52], 0.0f);
                        set_render_record_value((Node *)nodes->round_markers[0][0], 0, 100.0f);
                        set_render_record_value((Node *)nodes->round_markers[0][0]->child, 0, frame);
                        update_render_animation_node((RenderRecordNode *)nodes->round_markers[0][0]);
                    }
                    node = build_render_node_from_source(assets->resources->sources[2 * (scale & 1) + 0x51], 0.0f);
                    nodes->round_markers[0][state->round_slot] = node;
                }
                scale = find_character_animation_scale_key_index(state->characters[1]);
                slot = state->round_slot;
                if (state->round_flags[1][slot] != 0) {
                    node = build_render_node_from_source(assets->resources->sources[slot + (2 * (scale & 1) + 0x55)], 0.0f);
                    nodes->round_markers[1][state->round_slot] = node;
                }
            }
            break;
    }
}
