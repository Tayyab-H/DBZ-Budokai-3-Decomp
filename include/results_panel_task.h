#ifndef BUDOKAI3_RESULTS_PANEL_TASK_H
#define BUDOKAI3_RESULTS_PANEL_TASK_H

#include "m2c_prelude.h"
#include <stddef.h>

/* Script-driven round results panel (singleton D_0058D4F4), shared by its step callbacks
 * 255E10 (phase 0), 2559B0 (phase 1), 254DB0 (phases 3/4/5), 255610 (phase 2) and 254CD0
 * (phase 6), and by its render task (254650/254970/2547A0).
 *
 * 25A130 creates the task (register_tcb, priority 0x5410) and zeroes the 0x38-byte state at
 * task+0x30. round_slot changes only at 254DB0's phase-4 completion (one increment per script
 * phase-4 request handled by 254DB0); the first request after creation is consumed by 255E10
 * without an increment. The stock director (DATA_CMN/0165.d/05.spx, child entry 0x2C61) issues
 * exactly three requests per run, so round_slot is 0, 1 or 2 at every history access and
 * round_flags[side][round_slot] stays inside its row; round_markers is reached only behind the
 * native round_slot < 2 tests.
 *
 * Lifetime: the opener exists only in that script, which is started only as the scene pending
 * script (init[0] = 1AF010), i.e. at scene start or hard restart, after any live panel has been
 * retired (21CA20) or the singleton table zeroed (25A0E0). The other action-script sources are
 * stage scripts (0x51CD10, stage bundle entry 3) or character scripts (char+0x1EE8, character
 * bundle entry 3), never 0165. Any panel left alive at the end of one run is retired before the next opener. */

typedef struct RenderSource RenderSource;
typedef struct Node Node;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct RenderNode RenderNode;
typedef struct PanelTask PanelTask;
typedef struct PanelRenderTask PanelRenderTask;
typedef void (*PanelStep)(PanelTask *);
typedef void (*PanelRenderStep)(PanelRenderTask *);

struct RenderNode {
    u8 pad00[0x10];
    f32 frame;
    u8 pad14[0x18];
    RenderNode *child;
};

typedef struct {
    u8 pad00[0x04];
    RenderNode *primary;
    RenderNode *selector_8;
    RenderNode *selector_2;
    RenderNode *selector_1;
    RenderNode *selector_4;
    RenderNode *side_nodes[2];
    RenderNode *round_markers[2][2];
    RenderNode *result;
    RenderNode *transition;
} PanelNodes;

/* Scheduler record (name, masks, priority, callbacks, links) followed by the panel payload. */
struct PanelRenderTask {
    u8 pad00[0x1C];
    PanelRenderStep step;
    u8 pad20[0x10];
    PanelNodes nodes;
};

typedef struct PanelState {
    PanelRenderTask *render_task;
    s32 phase;
    f32 time;
    f32 result_duration;
    f32 duration;
    f32 exit_duration;
    u16 used_flags;
    u16 active_flags;
    u16 side_flags[2];
    s16 characters[2];
    s16 round_flags[2][3]; /* [side][round_slot]: side 0 at +0x24, side 1 at +0x2A */
    u8 pad30[2];
    s16 round_slot;
    s16 alternate_result;
    u8 pad36[2];
} PanelState;

struct PanelTask {
    u8 pad00[0x1C];
    PanelStep step;
    u8 pad20[0x10];
    PanelState state;
};

typedef struct {
    u8 pad00[0x14];
    RenderSource **sources;
} PanelResources;

typedef struct {
    u8 pad00[0xE60];
    u8 *translation_base;
    u8 padE64[4];
    PanelResources *resources;
} PanelAssets;

typedef struct {
    u8 pad00[0x88EC];
    s32 paused;
} PanelModalContext;

typedef char PanelStateSize[(sizeof(PanelState) == 0x38) ? 1 : -1];
typedef char PanelStateOffset[(offsetof(PanelTask, state) == 0x30) ? 1 : -1];
typedef char PanelNodesOffset[(offsetof(PanelRenderTask, nodes) == 0x30) ? 1 : -1];
typedef char PanelSideOffset[(offsetof(PanelNodes, side_nodes) == 0x18) ? 1 : -1];
typedef char PanelMarksOffset[(offsetof(PanelNodes, round_markers) == 0x20) ? 1 : -1];
typedef char PanelResultOffset[(offsetof(PanelNodes, result) == 0x30) ? 1 : -1];
typedef char PanelCharOffset[(offsetof(PanelState, characters) == 0x20) ? 1 : -1];
typedef char PanelHistoryOffset[(offsetof(PanelState, round_flags) == 0x24 && sizeof(((PanelState *)0)->round_flags[0]) == 6) ? 1 : -1];
typedef char PanelSlotOffset[(offsetof(PanelState, round_slot) == 0x32 && offsetof(PanelState, alternate_result) == 0x34) ? 1 : -1];
typedef char PanelBankOffset[(offsetof(PanelAssets, resources) == 0xE68 && offsetof(PanelResources, sources) == 0x14) ? 1 : -1];

void FUN_001e9b00(s32, s32, u32, void *, f32, f32);
void FUN_002543b0(PanelState *);
void FUN_00254650(PanelRenderTask *);
void FUN_002547a0(PanelRenderTask *);
void FUN_00254970(PanelRenderTask *);
void FUN_00254db0(PanelTask *);
void FUN_00255610(PanelTask *);
void FUN_002559b0(PanelTask *);
void advance_render_animation_node(RenderRecordNode *, f32);
RenderNode *build_render_node_from_source(RenderSource *, f32);
void collect_render_node_graph(CollectRenderNode *, s32);
s32 find_character_animation_scale_key_index(s32);
void set_render_record_value(Node *, s32, f32);
void set_resource_translation_context(u8 *, s32);
void update_render_animation_node(RenderRecordNode *);

extern PanelAssets *D_0046FDFC;
extern PanelModalContext *D_00470570;
extern s32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern f32 D_00470710;

static inline void activate_panel_resources(PanelAssets *assets)
{
    u8 *base = assets->translation_base;
    D_00470704 = base;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(base, 0x04000000);
    D_00470238 = 0;
}

#endif
