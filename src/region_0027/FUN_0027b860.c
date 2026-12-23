#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct tcb_record tcb_record;
typedef void (*SelectionStep)(u8 *);
typedef struct {
    u8 reserved[0x14];
    const RenderGraphSourceNode **pane_sources;
    u8 reserved18[4];
    const RenderGraphSourceNode **track_sources;
} SelectionResources;
typedef struct {
    u8 reserved[8];
    SelectionResources *resources;
    u8 *resource_base;
} SelectionMenu;
typedef struct {
    s8 stage, pane_built, fade_stage, reset_choice, character, costume;
    u8 side_flags, side, reserved08[2], state, progress, tint, variant;
    u8 reserved0E[0x1A];
    void *character_cursor;
    tcb_record *visual_task;
    void *preview_fade;
    void *transition;
    u8 reserved38[0x14];
    RenderRecordNode *character_node, *pane_node;
    u8 reserved54[8];
    f32 opacity, opacity_target, opacity_step;
} SelectionOwner;
typedef struct {
    u8 reserved[0x1C];
    SelectionStep step;
    u8 reserved20[0x10];
    SelectionOwner *owner;
} SelectionTask;

extern SelectionMenu *D_00470810;
extern u8 *D_00470704;
extern s32 D_00470238, D_00470708, D_0047070C;
extern s16 D_0046B560[], D_0058F664[];
extern u8 D_0058F668[], D_0058F66E[], D_0058F670[];
extern void FUN_0027cb20(u8 *);
extern void FUN_002f9510(void *, f32, f32);
extern void FUN_00280d90(tcb_record *, f32, f32);
extern void FUN_002b7200(void *, f32, f32);
extern void FUN_00280df0(tcb_record *, s16);
extern void FUN_00280e40(tcb_record *, s16);
extern void FUN_002b71e0(void *, s16, s16);
extern void FUN_002b7230(void *, s16, s16);
extern s8 FUN_002828c0(void *);
extern s8 FUN_002828d0(void *);
extern void FUN_002829a0(u8 *);
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern RenderRecordNode *build_render_node_from_source(const RenderGraphSourceNode *, f32);
extern RenderRecordNode *acquire_render_record_node(const RenderGraphSourceNode *, f32);

static inline void refresh_pane(SelectionOwner *o)
{
    SelectionMenu *menu = D_00470810;
    s32 pane = (o->side != 0) ^ 1;
    if (o->pane_built != 1) {
        u8 *base;
        o->pane_built = 1;
        base = menu->resource_base;
        D_00470704 = base;
        D_0047070C = 0x3000;
        D_00470708 = 0;
        set_resource_translation_context(base, 0x3000);
        D_00470238 = 0;
        if (o->pane_node != 0)
            collect_render_node_graph((CollectRenderNode *)o->pane_node, 1);
        o->pane_node = build_render_node_from_source(menu->resources->pane_sources[pane], 0.0f);
    }
}

static inline void set_opacity(SelectionOwner *o, f32 target, f32 frames)
{
    f32 step;
    o->opacity_target = target;
    step = (target - o->opacity) / frames;
    o->opacity_step = step;
    o->opacity += step;
    if (o->character_cursor)
        FUN_002f9510(o->character_cursor, target, frames);
    if (o->visual_task)
        FUN_00280d90(o->visual_task, target, frames);
    if (o->preview_fade)
        FUN_002b7200(o->preview_fade, target, frames);
}

static inline void record_choice(SelectionOwner *o)
{
    s16 side = (s16)o->side;
    D_0058F664[side] = o->character;
    D_0058F668[side] = (u8)o->costume;
    D_0058F66E[side] = o->tint;
    D_0058F670[side] = o->variant;
}

static inline void reset_character(SelectionOwner *o, SelectionMenu *menu)
{
    o->reset_choice = 0;
    o->character = 0x26;
    o->costume = 0;
    record_choice(o);
    if (o->character_node)
        collect_render_node_graph((CollectRenderNode *)o->character_node, 1);
    o->character_node = acquire_render_record_node(*(const RenderGraphSourceNode **)((u8 *)menu->resources->track_sources + ((o->character + 0x69) * 4)), 0.0f);
    FUN_00280e40(o->visual_task, o->character);
    FUN_002b7230(o->preview_fade, D_0046B560[o->character], o->costume);
}

void FUN_0027b860(u8 *task_bytes)
{
    SelectionTask *task = (SelectionTask *)task_bytes;
    SelectionOwner *owner = task->owner;
    SelectionMenu *menu = D_00470810;
    s32 result;
    if (owner->stage == 4) {
        owner->fade_stage = -1;
        refresh_pane(owner);
        set_opacity(task->owner, 1.0f, 10.0f);
        if (owner->reset_choice)
            reset_character(owner, menu);
        task->step = FUN_0027cb20 == 0 ? (SelectionStep)0 : FUN_0027cb20;
        return;
    }
    if (owner->transition == 0)
        return;
    if (owner->state == 2) {
        owner->variant = (u8)FUN_002828c0(owner->transition);
        record_choice(owner);
    }
    result = FUN_002828d0(owner->transition);
    if (result == -1)
        return;
    if (result == 0) {
        FUN_002829a0(owner->transition);
        owner->transition = 0;
        owner->stage = 4;
        owner->fade_stage = -1;
        owner->progress = 0;
        if (owner->reset_choice)
            reset_character(owner, menu);
        refresh_pane(owner);
        task->step = FUN_0027cb20 == 0 ? (SelectionStep)0 : FUN_0027cb20;
        return;
    }
    if (result == 1) {
        FUN_002829a0(owner->transition);
        owner->transition = 0;
        owner->fade_stage = 1;
        owner->progress = 0;
        FUN_00280df0(owner->visual_task, owner->character);
        FUN_002b71e0(owner->preview_fade, D_0046B560[owner->character], owner->costume);
        set_opacity(task->owner, 0.5f, 30.0f);
        return;
    }
}