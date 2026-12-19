#include "m2c_prelude.h"
#include "render_effect_sampler.h"
#include <stddef.h>

typedef struct RenderRecordNode RenderRecordNode;
typedef struct NodeContext NodeContext;
struct RenderRecordNode {
    NodeContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
};
typedef struct { u8 pad00[0x1C]; void **tracks; } StageRenderBank;
typedef struct {
    StageRenderBank *bank;
    u8 *translation;
    u8 pad08[0xC];
    RenderRecordNode *background;
    RenderRecordNode *cursor;
    RenderRecordNode *common[3];
    RenderRecordNode *overlay;
    RenderRecordNode *decorations[5];
    u8 pad40[0x221];
    u8 entry_count;
    u8 pad262[2];
    u8 mode;
    u8 previous_mode;
    u8 pad266[0x1E];
    f32 fade;
} StageAnimationOwner;
typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { u128 b, c; } StatePair;
typedef struct { Vec4 d, e; } StateTail;
typedef struct { Vec4 a; StatePair pair; StateTail tail; } RenderStateRecord;

typedef char verify_stage_mode[(offsetof(StageAnimationOwner, mode) == 0x264) ? 1 : -1];
typedef char verify_stage_fade[(offsetof(StageAnimationOwner, fade) == 0x284) ? 1 : -1];
typedef char verify_render_state[(sizeof(RenderStateRecord) == 0x50) ? 1 : -1];

void FUN_00285330(StageAnimationOwner *);
void FUN_00285aa0(StageAnimationOwner *, s16);
void advance_render_animation_node(RenderRecordNode *, f32);
void apply_render_position_vector(const f32 *);
void collect_render_queue_records(u8 *);
void load_default_render_state_record(RenderStateRecord *);
void pop_render_state_record(void);
void push_render_state_record(const RenderStateRecord *);
void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
void set_resource_translation_context(u8 *, s32);
void update_render_state_record(const RenderStateRecord *);
extern s32 D_00470238, D_00470708, D_0047070C;
extern f32 D_004703BC;
extern u8 *D_00470704;

static inline void clear_node_list(u8 *dst, u32 count)
{
    if (dst)
    {
        do
        {
            *dst = 0;
            count--;
            dst++;
        } while (count != 0);
    }
}

void FUN_002861b0(void *owner_pointer)
{
    f32 position[8];
    union { RenderStateRecord fields; f32 words[20]; } state;
    RenderRecordNode **list;
    RenderRecordNode *node;
    s32 i;
    s32 track;
    u8 *translation;

    StageAnimationOwner *owner = owner_pointer;
    RenderRecordNode *draw[9] = {0};
    draw[0] = owner->background;
    draw[1] = owner->common[0];
    draw[2] = owner->common[1];
    draw[3] = owner->common[2];
    draw[4] = owner->decorations[0];
    draw[5] = owner->decorations[1];
    draw[6] = owner->decorations[2];
    draw[7] = owner->decorations[3];
    draw[8] = owner->decorations[4];
    translation = owner->translation;
    D_00470704 = translation;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    set_resource_translation_context(translation, 0x7000);
    D_00470238 = 0;

    for (i = 0, list = draw; i < 9; ++i, ++list)
    {
        node = *list;
        if (node)
        {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records((u8 *)node);
        }
    }

    if (owner->mode != owner->previous_mode)
    {
        RenderRecordNode *restart[2] = {0};
        restart[0] = owner->cursor;
        restart[1] = owner->overlay;
        owner->previous_mode = owner->mode;
        {
            s32 index;
            RenderRecordNode **cursor;
            for (index = 0, cursor = restart; index < 2; ++index, ++cursor)
            {
                RenderRecordNode *reset = *cursor;
                if (reset)
                    reset->frame = D_004703BC;
            }
        }
    }

    node = owner->cursor;
    if (node)
    {
        load_default_render_state_record(&state.fields);
        push_render_state_record(0);
        switch (owner->mode)
        {
        case 1: track = 0x5D; break;
        case 3: track = 0x5F; break;
        case 4: case 5: track = 0x60; break;
        default: track = 0x5E; break;
        }
        sample_render_track_c_from_segment_chain(node->frame, owner->bank->tracks[track], position, -1);
        position[0] = 0.0f;
        position[1] = 0.0f;
        sample_render_track_d_from_segment_chain(node->frame, owner->bank->tracks[track], &state.words[4], -1);
        sample_render_effect_scale_from_segment_chain(node->frame, owner->bank->tracks[track], &state.words[12], -1);
        update_render_state_record(&state.fields);
        apply_render_position_vector(position);
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
        pop_render_state_record();
    }

    node = owner->overlay;
    if (node)
    {
        load_default_render_state_record(&state.fields);
        push_render_state_record(0);
        switch (owner->mode)
        {
        case 1: track = 0x1D; break;
        case 4: track = 0x20; break;
        case 5: track = 0x1F; break;
        default: track = -1; break;
        }
        if (track != -1)
        {
            sample_render_track_c_from_segment_chain(node->frame, owner->bank->tracks[track], position, -1);
            position[0] = 0.0f;
            position[1] = 0.0f;
            sample_render_track_d_from_segment_chain(node->frame, owner->bank->tracks[track], &state.words[4], -1);
            sample_render_effect_scale_from_segment_chain(node->frame, owner->bank->tracks[track], &state.words[12], -1);
            update_render_state_record(&state.fields);
            apply_render_position_vector(position);
        }
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
        pop_render_state_record();
    }
    FUN_00285330(owner);
    set_resource_translation_context(owner->translation, 0x7000);
    switch (owner->mode)
    {
    case 1: owner->fade += 0.02f; break;
    case 4: case 5: owner->fade -= 0.05f; break;
    default: owner->fade = 1.0f; break;
    }
    if (owner->fade < 0.0f)
        owner->fade = 0.0f;
    else if (!(owner->fade <= 1.0f))
        owner->fade = 1.0f;
    i = 0;
    if (i < (s32)owner->entry_count)
    {
        do
        {
            FUN_00285aa0(owner, (s16)i);
            i++;
        } while (i < owner->entry_count);
    }
}