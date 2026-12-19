#include "m2c_prelude.h"
#include <stddef.h>

typedef struct SelectionTask SelectionTask;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct tcb_record tcb_record;
typedef void (*SelectionStep)(u8 *);
typedef struct {
    u8 padding[0x14];
    const RenderGraphSourceNode **pane_sources;
} SelectionResources;
typedef struct {
    u8 padding[8];
    SelectionResources *resources;
    u8 *resource_base;
} SelectionMenu;
typedef struct {
    s8 stage;
    s8 pane_built;
    s8 fade_stage;
    u8 reset_choice;
    s8 character;
    s8 costume;
    u8 side_flags;
    u8 side;
    u8 padding08[3];
    u8 transition_progress;
    u8 padding0C[0x1C];
    void *character_cursor;
    tcb_record *visual_task;
    void *preview_fade;
    void *transition_task;
    u8 padding38[0x18];
    RenderRecordNode *pane_node;
    u8 padding54[8];
    f32 opacity;
    f32 opacity_target;
    f32 opacity_step;
} SelectionOwner;
struct SelectionTask {
    u8 padding00[0x1C];
    SelectionStep step;
    u8 padding20[0x10];
    SelectionOwner *owner;
};

typedef char OwnerTransitionOffset[offsetof(SelectionOwner, transition_task) == 0x34 ? 1 : -1];
typedef char OwnerOpacityOffset[offsetof(SelectionOwner, opacity) == 0x5C ? 1 : -1];
typedef char TaskOwnerOffset[offsetof(SelectionTask, owner) == 0x30 ? 1 : -1];

void FUN_0027cb20(u8 *);
s8 FUN_002e3230(void *);
void FUN_002e3300(void *);
void FUN_00280df0(tcb_record *, s16);
void FUN_002b71e0(void *, s16, s16);
void FUN_002f9510(void *, f32, f32);
void FUN_00280d90(void *, f32, f32);
void FUN_002b7200(void *, f32, f32);
void set_resource_translation_context(u8 *, s32);
void collect_render_node_graph(CollectRenderNode *, s32);
RenderRecordNode *build_render_node_from_source(const RenderGraphSourceNode *, f32);
extern u8 *D_00470810;
extern u8 *D_00470704;
extern s32 D_00470238, D_00470708, D_0047070C;
extern s16 D_0046B560[];

static inline void refresh_pane(SelectionOwner *owner)
{
    SelectionMenu *menu = (SelectionMenu *)D_00470810;
    s32 pane = (owner->side != 0) ^ 1;
    if (owner->pane_built != 1) {
        u8 *base;
        RenderRecordNode *old;
        owner->pane_built = 1;
        base = menu->resource_base;
        D_00470704 = base;
        D_0047070C = 0x3000;
        D_00470708 = 0;
        set_resource_translation_context(base, 0x3000);
        D_00470238 = 0;
        old = owner->pane_node;
        if (old != 0) {
            collect_render_node_graph((CollectRenderNode *)old, 1);
        }
        owner->pane_node = build_render_node_from_source(menu->resources->pane_sources[pane], 0.0f);
    }
}

static inline void set_selection_opacity(SelectionOwner *owner, f32 target, f32 frames)
{
    f32 step;
    owner->opacity_target = target;
    step = (target - owner->opacity) / frames;
    owner->opacity_step = step;
    owner->opacity += step;
    if (owner->character_cursor != 0) {
        FUN_002f9510(owner->character_cursor, target, frames);
    }
    if (owner->visual_task != 0) {
        FUN_00280d90(owner->visual_task, target, frames);
    }
    if (owner->preview_fade != 0) {
        FUN_002b7200(owner->preview_fade, target, frames);
    }
}

void FUN_0027bdf0(u8 *task_bytes)
{
    SelectionTask *task = (SelectionTask *)task_bytes;
    SelectionOwner *owner = task->owner;
    s8 status;
    if (owner->stage == 4) {
        owner->fade_stage = -1;
        owner->side_flags &= ~8;
        refresh_pane(owner);
        set_selection_opacity(task->owner, 1.0f, 10.0f);
        task->step = FUN_0027cb20 == 0 ? 0 : FUN_0027cb20;
        return;
    }
    if (owner->transition_task == 0) {
        return;
    }
    status = FUN_002e3230(owner->transition_task);
    if (status == -1) {
        return;
    }
    if (status == 0) {
        FUN_002e3300(owner->transition_task);
        owner->transition_task = 0;
        owner->stage = 4;
        owner->fade_stage = -1;
        owner->transition_progress = 0;
        refresh_pane(owner);
        task->step = FUN_0027cb20 == 0 ? 0 : FUN_0027cb20;
        return;
    }
    if (status == 1) {
        FUN_002e3300(owner->transition_task);
        owner->transition_task = 0;
        owner->fade_stage = 1;
        owner->transition_progress = 0;
        FUN_00280df0(owner->visual_task, owner->character);
        /* A loaded profile can supply a signed selection byte. Preserve the
           retail halfword lookup across its mapped EE data window. */
        FUN_002b71e0(owner->preview_fade,
                     *(const s16 *)((u32)D_0046B560 + (s32)owner->character * 2),
                     owner->costume);
        set_selection_opacity(task->owner, 0.5f, 30.0f);
        return;
    }
}
