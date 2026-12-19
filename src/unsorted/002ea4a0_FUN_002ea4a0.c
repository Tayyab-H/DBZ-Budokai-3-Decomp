#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} QuadVector;
typedef struct {
    u8 reserved00[0x20];
    f32 x, y;
} AnimationPosition;
typedef struct RenderRecordNode {
    u8 reserved00[0x30];
    AnimationPosition *position;
} RenderRecordNode;
typedef struct {
    u8 reserved00[0x10];
    s16 width, height;
} SceneTexture;
typedef struct {
    u8 reserved00[4];
    RenderRecordNode *backdrop;
    RenderRecordNode *overlay;
    s32 phase;
    u8 reserved10[0x38];
    s32 texture_index;
    SceneTexture *texture;
    u8 reserved50[4];
    u8 *overlay_base;
    u8 *texture_base;
} SceneState;

extern SceneState *D_00470958;
extern s32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_vu_render_record(const void *, const void *);
extern void flush_render_packet_batch(void);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_and_render_records_for_node(u8 *);

void FUN_002ea4a0(void)
{
    SceneState *state = D_00470958;
    if (state->backdrop && state->phase == 1) {
        QuadVector point_last __attribute__((aligned(16)));
        QuadVector point_first __attribute__((aligned(16)));
        QuadVector uv_last __attribute__((aligned(16)));
        QuadVector uv_first __attribute__((aligned(16)));
        u8 *header;
        AnimationPosition *position;
        SceneTexture *texture;
        u32 last_uv;
        u32 last_x;
        u32 last_y;

        position = state->backdrop->position;
        texture = state->texture;
        set_resource_translation_context(state->texture_base, 0x05100000);
        last_x = (u32)&point_last.x;
        last_y = (u32)&point_last.y;
        last_uv = (u32)&uv_last;
        point_first.x = position->x - 0.5f * (f32)texture->width;
        point_first.y = position->y - 0.5f * (f32)texture->height;
        point_first.z = 0.0f;
        point_first.w = 1.0f;
        *(f32 *)last_x = position->x + 0.5f * (f32)texture->width;
        *(f32 *)last_y = position->y + 0.5f * (f32)texture->height;
        point_last.z = 0.0f;
        point_last.w = 1.0f;
        uv_first.x = 0.0f;
        uv_first.y = 0.0f;
        uv_first.z = 1.0f;
        uv_first.w = 1.0f;
        *(f32 *)last_uv = (f32)texture->width - 0.5f;
        uv_last.y = (f32)texture->height - 0.5f;
        uv_last.z = 1.0f;
        uv_last.w = 1.0f;
        FUN_00136e80(0x40000c24, 0, state->texture_index, 0x44, 5);
        append_vu_render_record(&point_first, &uv_first);
        append_vu_render_record((QuadVector *)last_x, (QuadVector *)last_uv);
        flush_render_packet_batch();

        header = state->overlay_base;
        D_00470704 = header;
        D_0047070C = 0x05000000;
        D_00470708 = 0;
        set_resource_translation_context(header, 0x05000000);
        D_00470238 = 0;
        advance_render_animation_node(state->overlay, 1.0f);
        state->overlay->position->x += 0.5f * (point_first.x + *(f32 *)last_x);
        state->overlay->position->y += *(f32 *)last_y;
        collect_and_render_records_for_node((u8 *)state->overlay);
    }
}
