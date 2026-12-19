#include "results_panel_task.h"

typedef struct tcb_record tcb_record;
typedef struct { f32 x, y, z, w; } Vec4;
typedef unsigned __int128 Block;
typedef struct { Block b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;

s32 FUN_0021c460(s32);
void FUN_00257c30(tcb_record *);
void FUN_00258090(tcb_record *);
void pop_render_state_record(void);
void push_render_state_record(const RenderStateRecord *);

void FUN_00258310(tcb_record *record)
{
    PanelTask *task = (PanelTask *)record;
    PanelAssets *assets = D_0046FDFC;
    PanelState *panel = &task->state;
    PanelNodes *nodes = &panel->render_task->nodes;
    s32 paused;
    f32 angle;
    u8 *base;
    s32 i;
    s32 use_left;
    s32 scale;
    s32 variation;
    u16 left_flags;
    PanelRenderTask *render_task;

    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused != 0)
        return;

    panel->time += D_00470710;
    angle = (180.0f * panel->time) / panel->duration;
    base = assets->translation_base;
    D_00470704 = base;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(base, 0x04000000);
    D_00470238 = 0;
    set_render_record_value((Node *)nodes->primary, 1, angle);
    FUN_002543b0(panel);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    i = 0;
    do {
        s32 mask = i == 0 ? 1 : 2;
        push_render_state_record(0);
        advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[i], 1.0f);
        pop_render_state_record();
        scale = find_character_animation_scale_key_index(panel->characters[i]);
        if (!(panel->active_flags & mask)) {
            switch (panel->side_flags[i] & 0xF) {
                case 1:
                    panel->side_flags[i] = 1;
                    panel->active_flags |= (u16)mask;
                    break;
                case 2:
                    panel->side_flags[i] = 2;
                    panel->active_flags |= (u16)mask;
                    break;
                case 4:
                    panel->side_flags[i] = 4;
                    panel->active_flags |= (u16)mask;
                    break;
                case 8:
                    panel->side_flags[i] = 8;
                    panel->active_flags |= (u16)mask;
                    break;
                default:
                    panel->side_flags[i] = 0;
                    break;
            }
            if (panel->active_flags & mask) {
                s32 source_index;
                RenderNode *old;
                if (i == 0)
                    source_index = (scale & 1) + 0x2C;
                else
                    source_index = (scale & 1) + 0x2E;
                old = nodes->side_nodes[i];
                if (old != 0)
                    collect_render_node_graph((CollectRenderNode *)old, 1);
                push_render_state_record(0);
                nodes->side_nodes[i] = build_render_node_from_source(assets->resources->sources[source_index], 0.0f);
                pop_render_state_record();
                FUN_001e9b00(1, 0x2E, 0, 0, 0.0f, 1.0f);
            }
        }
        ++i;
    } while (i < 2);

    if (panel->time < panel->duration)
        return;

    panel->phase = 2;
    panel->time = 0.0f;
    task->step = FUN_00258090 == 0 ? 0 : (PanelStep)FUN_00258090;
    render_task = panel->render_task;
    render_task->step = FUN_00257c30 == 0 ? 0 : (PanelRenderStep)FUN_00257c30;

    {
        s32 cleared = 0;
        do {
            collect_render_node_graph((CollectRenderNode *)nodes->side_nodes[cleared], 1);
            nodes->side_nodes[cleared] = 0;
            ++cleared;
        } while (cleared < 2);
    }
    collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
    nodes->primary = 0;

    left_flags = panel->side_flags[0];
    if (left_flags != 0) {
        if (left_flags == panel->side_flags[1])
            use_left = 0;
        else
            use_left = 1;
    } else {
        if (panel->side_flags[1] != 0)
            use_left = 0;
        else
            use_left = 1;
    }

    if (use_left) {
        FUN_001e9b00(1, 0x2F, 0, 0, 0.0f, 1.0f);
        scale = find_character_animation_scale_key_index(panel->characters[0]);
        nodes->primary = build_render_node_from_source(assets->resources->sources[(scale & 1) + 0x5D], 0.0f);
        set_render_record_value((Node *)nodes->primary, 1, 0.0f);
        FUN_002543b0(panel);
        update_render_animation_node((RenderRecordNode *)nodes->primary);
        variation = FUN_0021c460(panel->characters[0]);
        if (variation == -1)
            variation = 2;
        nodes->result = build_render_node_from_source(assets->resources->sources[(variation & 1) + 0x63], 0.0f);
    } else {
        FUN_001e9b00(1, 0x30, 0, 0, 0.0f, 1.0f);
        panel->alternate_result = 1;
        scale = find_character_animation_scale_key_index(panel->characters[1]);
        nodes->primary = build_render_node_from_source(assets->resources->sources[(scale & 1) + 0x5F], 0.0f);
        set_render_record_value((Node *)nodes->primary, 1, 0.0f);
        FUN_002543b0(panel);
        update_render_animation_node((RenderRecordNode *)nodes->primary);
        variation = FUN_0021c460(panel->characters[1]);
        if (variation == -1)
            variation = 2;
        nodes->result = build_render_node_from_source(assets->resources->sources[(variation & 1) + 0x65], 0.0f);
    }
}
