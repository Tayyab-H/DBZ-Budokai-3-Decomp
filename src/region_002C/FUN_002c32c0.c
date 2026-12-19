#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderNode RenderNode;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct SceneResourceHeader {
    u8 pad00[0x1C];
    s32 *node_sources;
} SceneResourceHeader;

typedef struct SelectionScene {
    SceneResourceHeader *resources;
    u8 *resource_base;
    RenderRecordNode *animation;
    u8 pad0C[0x18];
    RenderNode *selection_node;
    u8 pad28[0xC];
    RenderNode *previous_node;
    RenderNode *next_node;
    u8 pad3C[0x60];
    void *transition_render;
    u8 padA0[0xB];
    u8 selection;
    u8 padAC;
    u8 unlocked_limit;
    u8 open_frame;
    s8 transition_kind;
    u8 padB0[0x14];
    f32 transition_time;
    s32 audio_route;
    u8 audio_started;
} SelectionScene;

typedef void (*SelectionStep)(u8 *);
typedef struct {
    u8 pad00[0x1C];
    SelectionStep step;
    u8 pad20[0x10];
    SelectionScene *scene;
} SelectionTask;

typedef char SelectionTaskSceneOffset[(offsetof(SelectionTask, scene) == 0x30) ? 1 : -1];
typedef char SelectionRenderOffset[(offsetof(SelectionScene, transition_render) == 0x9C) ? 1 : -1];
typedef char SelectionIndexOffset[(offsetof(SelectionScene, selection) == 0xAB) ? 1 : -1];
typedef char SelectionAudioOffset[(offsetof(SelectionScene, audio_started) == 0xCC) ? 1 : -1];

extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[];
extern u16 D_00493086[], D_0049308A[], D_004930EA[];
extern u8 D_004B4B57[];
extern f32 D_004E0614[], D_004E0618[];

void FUN_00133b50(s32, s32);
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_001f0810(s32, s32);
void FUN_001f0830(s32, s32);
void FUN_002b5fd0(u64, u8);
void FUN_002c0490(void *, s64);
void FUN_002c0860(void *);
void FUN_002c3120(u8 *);
void FUN_002c3220(u8 *);

RenderNode *acquire_render_record_node(s32, f32);
void advance_render_animation_node(RenderRecordNode *, f32);
void collect_render_node_graph(CollectRenderNode *, s32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
s32 get_audio_route_state(s32);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, char);
void set_resource_translation_context(u8 *, s32);

static inline void set_selection_resource_context(SelectionScene *scene)
{
    u8 *base = scene->resource_base;
    D_00470704 = base;
    D_0047070C = 0x2000;
    D_00470708 = 0;
    set_resource_translation_context(base, 0x2000);
    D_00470238 = 0;
}

static inline void start_selection_audio(SelectionScene *scene)
{
    scene->audio_route = request_audio_resource_on_route(1, 0x21123, 0);
    set_audio_route_gain(scene->audio_route, D_004E0618[0]);
    set_audio_route_state(scene->audio_route, 0);
    scene->audio_started = 1;
}

static inline void play_selection_cue(s32 cue)
{
    FUN_00143f20(0, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f)) {
        FUN_00143d60(0, 0, cue, 0);
    }
}

static inline void replace_existing_selection_arrows(SelectionScene *scene)
{
    RenderNode *old = scene->previous_node;
    if (old != 0) {
        collect_render_node_graph((CollectRenderNode *)old, 1);
        scene->previous_node = acquire_render_record_node(scene->resources->node_sources[0x20], 0.0f);
    }
    old = scene->next_node;
    if (old != 0) {
        collect_render_node_graph((CollectRenderNode *)old, 1);
        scene->next_node = acquire_render_record_node(scene->resources->node_sources[0x21], 0.0f);
    }
}

static inline void ensure_selection_arrows(SelectionScene *scene)
{
    set_selection_resource_context(scene);
    if (scene->previous_node == 0) {
        scene->previous_node = acquire_render_record_node(scene->resources->node_sources[0x1C], 0.0f);
    }
    set_selection_resource_context(scene);
    if (scene->next_node == 0) {
        scene->next_node = acquire_render_record_node(scene->resources->node_sources[0x1D], 0.0f);
    }
}

void FUN_002c32c0(u8 *task_bytes)
{
    SelectionTask *task = (SelectionTask *)task_bytes;
    SelectionScene *scene = task->scene;
    RenderRecordNode *animation;
    s32 action;

    if ((D_00492FCE[0] | D_00493086[0]) & 1) {
        FUN_002b5fd0(0x0080004000040000ULL, 3);
    }
    if (!scene->audio_started && get_audio_route_state(scene->audio_route) == 5) {
        start_selection_audio(scene);
    }

    action = D_00492FCE[0] | D_00493086[0];
    if (action & 0x4000) {
        if (scene->selection <= scene->unlocked_limit) {
            play_selection_cue(3);
            scene->transition_time = 20.0f;
            scene->audio_started = 1;
            scene->transition_kind = 2;
            set_selection_resource_context(scene);
            replace_existing_selection_arrows(scene);
            D_004B4B57[0] = scene->selection;
            FUN_002c0490(scene->transition_render, -1);
            task->step = FUN_002c3120 == 0 ? 0 : FUN_002c3120;
        } else {
            play_selection_cue(6);
        }
    } else if (action & 0x1000) {
        play_selection_cue(5);
        FUN_001f0830(5, 0);
        FUN_001f0810(10, 0);
        scene->transition_kind = 3;
        set_selection_resource_context(scene);
        replace_existing_selection_arrows(scene);
        task->step = FUN_002c3220 == 0 ? 0 : FUN_002c3220;
    } else {
        s32 navigation = (D_00492FD2[0] | D_00493032[0]) |
                         (D_0049308A[0] | D_004930EA[0]);
        if (navigation & 0x50) {
            s16 frame;
            RenderNode *old;
            if (navigation & 0x10) {
                if ((s32)scene->selection > 0) {
                    play_selection_cue(2);
                    scene->selection -= 1;
                    ensure_selection_arrows(scene);
                    if (scene->selection == 0) {
                        set_selection_resource_context(scene);
                        old = scene->previous_node;
                        if (old != 0) {
                            collect_render_node_graph((CollectRenderNode *)old, 1);
                        }
                        scene->previous_node = acquire_render_record_node(scene->resources->node_sources[0x22], 0.0f);
                    }
                }
            } else if ((s32)scene->selection < 2 || scene->selection < scene->unlocked_limit) {
                play_selection_cue(2);
                scene->selection += 1;
                ensure_selection_arrows(scene);
                if ((s32)scene->selection >= 2 && scene->selection >= scene->unlocked_limit) {
                    set_selection_resource_context(scene);
                    old = scene->next_node;
                    if (old != 0) {
                        collect_render_node_graph((CollectRenderNode *)old, 1);
                    }
                    scene->next_node = acquire_render_record_node(scene->resources->node_sources[0x23], 0.0f);
                }
            }
            if (!scene->audio_started) {
                start_selection_audio(scene);
            }
            frame = (s16)(scene->selection <= scene->unlocked_limit ? scene->open_frame : 3);
            FUN_002c0490(scene->transition_render, frame);
            set_selection_resource_context(scene);
            old = scene->selection_node;
            if (old != 0) {
                collect_render_node_graph((CollectRenderNode *)old, 1);
            }
            /* The original resource table indexes the scene's current selection here. */
            scene->selection_node = acquire_render_record_node(*(s32 *)((u8 *)scene->resources->node_sources + ((scene->selection + 0x2A) * 4)), 0.0f);
        }
    }

    set_selection_resource_context(scene);
    set_selection_resource_context(scene);
    animation = scene->animation;
    if (animation != 0) {
        advance_render_animation_node(animation, 1.0f);
        collect_render_queue_records((u8 *)animation);
    }
    FUN_002c0860(scene);
    flush_render_queue_records();
    FUN_00133b50(0, 0);
}
