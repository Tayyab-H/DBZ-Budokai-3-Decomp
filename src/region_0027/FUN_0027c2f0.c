#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderNode RenderNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct RenderTimeline RenderTimeline;
typedef struct RenderSource RenderSource;
typedef struct tcb_record tcb_record;

typedef struct {
    u8 pad00[0x14];
    RenderSource **pane_sources;
    u8 pad18[4];
    RenderTimeline **preview_timelines;
} SelectionMenuResources;

typedef struct {
    u8 pad00[8];
    SelectionMenuResources *resources;
    u8 *resource_base;
} SelectionMenu;

typedef struct {
    s8 stage;
    s8 pane_built;
    s8 fade_stage;
    s8 reset_choice;
    s8 character;
    s8 costume;
    u8 pad06;
    u8 side;
    u8 pad08;
    u8 enabled_count;
    u8 scene_mode;
    u8 transition_progress;
    u8 selection_flags;
    u8 finish_mode;
    u8 pad0E[2];
    s64 enabled;
    u64 pending_enabled;
    u64 allowed;
    void *character_cursor;
    tcb_record *visual_task;
    void *preview_fade;
    s32 transition_tick;
    u8 pad38[0x14];
    RenderNode *character_preview;
    RenderNode *pane_node;
    u8 pad54[8];
    f32 opacity;
    f32 opacity_target;
    f32 opacity_step;
    u8 pad68[0x10];
    u8 *profile_row;
} SelectionOwner;

typedef void (*SelectionStep)(u8 *);
typedef struct {
    u8 pad00[0x1C];
    SelectionStep step;
    u8 pad20[0x10];
    SelectionOwner *owner;
} SelectionTask;

typedef char OwnerMaskOffset[(offsetof(SelectionOwner, enabled) == 0x10) ? 1 : -1];
typedef char OwnerCursorOffset[(offsetof(SelectionOwner, character_cursor) == 0x28) ? 1 : -1];
typedef char OwnerPreviewOffset[(offsetof(SelectionOwner, character_preview) == 0x4C) ? 1 : -1];
typedef char OwnerProfileOffset[(offsetof(SelectionOwner, profile_row) == 0x78) ? 1 : -1];
typedef char ResourceTableOffset[(offsetof(SelectionMenuResources, preview_timelines) == 0x1C) ? 1 : -1];
typedef char SelectionTaskOwnerOffset[(offsetof(SelectionTask, owner) == 0x30) ? 1 : -1];

void FUN_0027a4c0(SelectionOwner *);
void FUN_0027b860(u8 *);
void FUN_0027bdf0(u8 *);
void FUN_0027c140(u8 *);
void FUN_0027cb20(u8 *);
s8 FUN_0027d3b0(s16, s16);
void FUN_00280d90(void *, f32, f32);
void FUN_00280df0(tcb_record *, s16);
void FUN_00280e40(tcb_record *, s16);
void FUN_002b71e0(void *, s16, s16);
void FUN_002b7200(void *, f32, f32);
void FUN_002b7230(void *, s16, s16);
void FUN_002f91c0(void *, s64);
void FUN_002f9510(void *, f32, f32);
RenderNode *acquire_render_record_node(RenderTimeline *, f32);
RenderNode *build_render_node_from_source(RenderSource *, f32);
void collect_render_node_graph(CollectRenderNode *, s32);
void set_resource_translation_context(u8 *, s32);

extern s16 D_0046B560[];
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C;
extern u8 *D_00470810;
extern s8 D_0058F660[];
extern s16 D_0058F664[];
extern s8 D_0058F668[];
extern u8 D_0058F66E[];
extern u8 D_0058F670[];

static inline void store_side_selection(SelectionOwner *owner)
{
    s16 side = (s16)owner->side;
    D_0058F664[side] = owner->character;
    D_0058F668[side] = owner->costume;
    D_0058F66E[side] = owner->selection_flags;
    D_0058F670[side] = owner->finish_mode;
}

#define ENTER_IDLE_DISPLAY(owner) do { \
    SelectionMenu *pane_menu = (SelectionMenu *)D_00470810; \
    s32 side = (owner)->side != 0; \
    s32 pane_index = side ^ 1; \
    if ((owner)->pane_built != 1) { \
        u8 *base; \
        RenderNode *old; \
        (owner)->pane_built = 1; \
        base = pane_menu->resource_base; \
        D_00470704 = base; \
        D_0047070C = 0x3000; \
        D_00470708 = 0; \
        set_resource_translation_context(base, 0x3000); \
        D_00470238 = 0; \
        old = (owner)->pane_node; \
        if (old != 0) { \
            collect_render_node_graph((CollectRenderNode *)old, 1); \
        } \
        (owner)->pane_node = build_render_node_from_source(pane_menu->resources->pane_sources[pane_index], 0.0f); \
    } \
} while (0)

#define SET_PREVIEW_FADE(owner_expr, target, duration) do { \
    SelectionOwner *fade_owner = (owner_expr); \
    f32 step; \
    fade_owner->opacity_target = (target); \
    step = ((target) - fade_owner->opacity) / (duration); \
    fade_owner->opacity_step = step; \
    fade_owner->opacity += step; \
    if (fade_owner->character_cursor != 0) { \
        FUN_002f9510(fade_owner->character_cursor, (target), (duration)); \
    } \
    if (fade_owner->visual_task != 0) { \
        FUN_00280d90(fade_owner->visual_task, (target), (duration)); \
    } \
    if (fade_owner->preview_fade != 0) { \
        FUN_002b7200(fade_owner->preview_fade, (target), (duration)); \
    } \
} while (0)

static inline void update_blank_selection(SelectionOwner *owner, SelectionMenu *menu)
{
    RenderNode *old;
    owner->reset_choice = 0;
    owner->character = 0x26;
    owner->costume = 0;
    store_side_selection(owner);

    old = owner->character_preview;
    if (old != 0) {
        collect_render_node_graph((CollectRenderNode *)old, 1);
    }
    owner->character_preview = acquire_render_record_node(
        *(RenderTimeline **)((u8 *)menu->resources->preview_timelines + ((owner->character + 0x69) * 4)), 0.0f);
    FUN_00280e40(owner->visual_task, owner->character);
    FUN_002b7230(owner->preview_fade, D_0046B560[owner->character], owner->costume);
}

static inline void begin_half_opacity(SelectionTask *task, SelectionOwner *owner)
{
    owner->transition_tick = 0;
    owner->fade_stage = 1;
    owner->transition_progress = 0;
    FUN_00280df0(owner->visual_task, owner->character);
    FUN_002b71e0(owner->preview_fade, D_0046B560[owner->character], owner->costume);
    SET_PREVIEW_FADE(task->owner, 0.5f, 30.0f);
}

void FUN_0027c2f0(u8 *task_bytes)
{
    SelectionTask *task = (SelectionTask *)task_bytes;
    SelectionMenu *menu;
    s8 *selection_state;
    s8 pending_costume;
    SelectionOwner *owner;

    owner = task->owner;
    menu = (SelectionMenu *)D_00470810;
    selection_state = D_0058F660;

    if (owner->transition_tick == 0) {
        u64 pending = owner->pending_enabled;
        if (owner->enabled != pending) {
            s32 count, i;
            s64 enabled;
            count = 0;
            i = 0;
            owner->enabled = pending & owner->allowed;
            owner->pending_enabled = pending & owner->allowed;
            enabled = owner->enabled;
            do {
                if (enabled & (1ULL << i)) {
                    ++count;
                }
                ++i;
            } while (i < 0x27);
            owner->enabled_count = (u8)count;
            FUN_002f91c0(owner->character_cursor, owner->enabled);
        }
    }

    FUN_0027a4c0(owner);
    pending_costume = selection_state[owner->side + 0xC];
    if (pending_costume != -1) {
        s8 actual;
        owner->costume = pending_costume;
        selection_state[owner->side + 0xC] = -1;
        store_side_selection(owner);
        actual = FUN_0027d3b0(owner->side, 0);
        owner->costume = actual;
        owner->profile_row[owner->character + 0x420] = actual;
        FUN_002b7230(owner->preview_fade, D_0046B560[owner->character], owner->costume);
    }

    switch (owner->scene_mode) {
        case 1:
            owner = task->owner;
            if (owner->fade_stage != 1) {
                begin_half_opacity(task, owner);
            }
            return;
        case 7:
            FUN_0027c140(task_bytes);
            return;
        case 2:
        case 3:
        case 4:
            FUN_0027b860(task_bytes);
            return;
        case 6: {
            SelectionOwner *moving = task->owner;
            if (moving->transition_progress == 3) {
                ENTER_IDLE_DISPLAY(moving);
                moving->transition_tick = 0;
                moving->stage = 4;
                moving->fade_stage = -1;
                moving->transition_progress = 0;
                task->step = FUN_0027cb20 == 0 ? 0 : FUN_0027cb20;
            }
            return;
        }
        case 5:
            FUN_0027bdf0(task_bytes);
            return;

        case 0:
        default:
            if (owner->stage == 4) {
                owner->fade_stage = -1;
                ENTER_IDLE_DISPLAY(owner);
                SET_PREVIEW_FADE(task->owner, 1.0f, 10.0f);
                if (owner->reset_choice != 0) {
                    update_blank_selection(owner, menu);
                }
                task->step = FUN_0027cb20 == 0 ? 0 : FUN_0027cb20;
                return;
            }
            if (owner->transition_progress == 3) {
                ENTER_IDLE_DISPLAY(owner);
                owner->transition_tick = 0;
                owner->stage = 4;
                owner->fade_stage = -1;
                owner->transition_progress = 0;
                if (owner->reset_choice != 0) {
                    update_blank_selection(owner, menu);
                }
                task->step = FUN_0027cb20 == 0 ? 0 : FUN_0027cb20;
                return;
            }
            if (owner->transition_progress == 2) {
                begin_half_opacity(task, owner);
                return;
            }
            return;
    }
}
