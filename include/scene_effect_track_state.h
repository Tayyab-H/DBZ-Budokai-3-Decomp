#ifndef DBZ3_SCENE_EFFECT_TRACK_STATE_H
#define DBZ3_SCENE_EFFECT_TRACK_STATE_H

#include <stddef.h>
#include <stdint.h>

#include "render_record_queue.h"

/* The common offsets through +0x3C are used by 0x002D0530 and its scene
 * callbacks; the later +0x40/+0x44 fields are confirmed by 0x002D12B0.
 * The wrapper and track descriptor layouts behind track_owner remain
 * provisional; their table is accessed through the observed +0x1C pointer. */
typedef struct SceneEffectRenderContext {
    uint32_t track_owner;              /* +0x00 */
    uint32_t resource_header;          /* +0x04 */
    RenderRecordNode *scene_nodes_08_17[4]; /* +0x08 */
    RenderRecordNode *slot_node[3];    /* +0x18 */
    RenderRecordNode *scene_node_24;   /* +0x24 */
    RenderRecordNode *secondary_node;  /* +0x28 */
    RenderRecordNode *scene_node_2c;   /* +0x2c */
    uint32_t scene_object_30;           /* +0x30: forwarded to scene/audio selector */
    uint8_t unknown_34;                /* +0x34 */
    uint8_t selected_slot;             /* +0x35 */
    uint8_t unknown_36;                /* +0x36 */
    uint8_t active_mode;               /* +0x37 */
    uint8_t previous_mode;             /* +0x38 */
    uint8_t scene_variant_39;          /* +0x39: selected 0..2 before route load */
    uint8_t scene_audio_variant_3a;    /* +0x3A: selected value 7/8 or 0..2 */
    uint8_t unknown_3b;                /* +0x3B */
    float remaining_time_3c;            /* +0x3c */
    int32_t audio_route_index_40;       /* +0x40: route argument to 0x0012DB00/0x0012DC30 */
    uint8_t audio_route_initialized_44; /* +0x44: one-time route setup guard */
    uint8_t unknown_45_47[3];           /* +0x45 */
} SceneEffectRenderContext;

typedef char SceneEffectRenderContext_size_is_0x48[
    (sizeof(SceneEffectRenderContext) == 0x48) ? 1 : -1];
typedef char SceneEffectRenderContext_slot_node_at_0x18[
    (offsetof(SceneEffectRenderContext, slot_node) == 0x18) ? 1 : -1];
typedef char SceneEffectRenderContext_active_mode_at_0x37[
    (offsetof(SceneEffectRenderContext, active_mode) == 0x37) ? 1 : -1];
typedef char SceneEffectRenderContext_remaining_time_at_0x3c[
    (offsetof(SceneEffectRenderContext, remaining_time_3c) == 0x3c) ? 1 : -1];
typedef char SceneEffectRenderContext_audio_route_at_0x40[
    (offsetof(SceneEffectRenderContext, audio_route_index_40) == 0x40) ? 1 : -1];
typedef char SceneEffectRenderContext_audio_init_at_0x44[
    (offsetof(SceneEffectRenderContext, audio_route_initialized_44) == 0x44) ? 1 : -1];

typedef SceneEffectRenderContext SceneEffectTrackState;

void apply_scene_effect_track_state(SceneEffectTrackState *state);

#endif
