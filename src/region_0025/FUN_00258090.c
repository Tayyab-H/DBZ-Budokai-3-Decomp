#include "results_panel_task.h"

typedef struct tcb_record tcb_record;
void FUN_00257fb0(tcb_record *);
void FUN_00257bc0(tcb_record *);
Node *FUN_00259cc0(RenderNode *, s32);

void FUN_00258090(tcb_record *record)
{
    PanelTask *task = (PanelTask *)record;
    PanelAssets *assets = D_0046FDFC;
    PanelState *panel = &task->state;
    PanelNodes *nodes = &panel->render_task->nodes;
    s32 paused;
    s32 index, key, i;
    f32 scale;
    u8 *entry;
    PanelRenderTask *render_task;

    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused != 0)
        return;

    panel->time += D_00470710;
    activate_panel_resources(assets);
    advance_render_animation_node((RenderRecordNode *)nodes->result, 1.0f);
    set_render_record_value((Node *)nodes->primary, 1, panel->time);
    FUN_002543b0(panel);
    i = 0;
    entry = (u8 *)panel;
    do {
        key = find_character_animation_scale_key_index(*(s16 *)(entry + 0x20));
        switch (*(u16 *)(entry + 0x1c)) {
            case 1: scale = 1.0f; break;
            case 2: scale = 2.0f; break;
            case 4: scale = 4.0f; break;
            case 8: scale = 3.0f; break;
            default: scale = 0.0f; break;
        }
        if (i == 0)
            index = 125 + 3 * (key & 1);
        else
            index = 131 + 3 * (key & 1);
        set_render_record_value(FUN_00259cc0(nodes->primary, index), 0, scale);
        i++;
        entry += 2;
    } while (i < 2);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    if (panel->time < 100.0f)
        return;
    panel->phase = 3;
    panel->time = 0.0f;
    task->step = FUN_00257fb0 == 0 ? 0 : (PanelStep)FUN_00257fb0;
    render_task = panel->render_task;
    render_task->step = FUN_00257bc0 == 0 ? 0 : (PanelRenderStep)FUN_00257bc0;
    if (nodes->primary != 0)
        collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
    nodes->primary = 0;
    activate_panel_resources(assets);
    key = find_character_animation_scale_key_index(panel->characters[0]);
    index = (key & 1) + 0x61;
    nodes->primary = build_render_node_from_source(assets->resources->sources[index], 0.0f);
}
