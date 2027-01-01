#include "m2c_prelude.h"
#include <stddef.h>

typedef struct AnimationSegment AnimationSegment;
typedef struct RenderRecordNode {
    AnimationSegment *context;
    u8 pad04[0xC];
    f32 frame;
} RenderRecordNode;
typedef struct TimelineBank {
    u8 pad00[0x1C];
    AnimationSegment **timeline;
} TimelineBank;
typedef struct SceneOwner {
    u8 pad00[8];
    TimelineBank *bank;
    u8 *resource;
} SceneOwner;
typedef struct SceneRenderer {
    u8 selected;
    u8 pad01[3];
    s8 side;
    u8 pad05[3];
    u8 mode;
    u8 previous_mode;
    u8 pad0A[0xA];
    RenderRecordNode *first;
    RenderRecordNode *second;
    RenderRecordNode *third;
    RenderRecordNode *spotlight;
    RenderRecordNode *choices[3];
    RenderRecordNode *fourth;
    RenderRecordNode *fifth;
    RenderRecordNode *cursor;
    RenderRecordNode *static_node;
    RenderRecordNode *model[7];
} SceneRenderer;

typedef struct RenderStateRecord RenderStateRecord;
typedef union {
    f32 field[20];
    u128 alignment;
} SceneDrawState;
typedef union {
    f32 field[8];
    u128 alignment;
} SceneSample;

typedef char LayoutCheck[
    (offsetof(SceneRenderer, side) == 4 && offsetof(SceneRenderer, mode) == 8 &&
     offsetof(SceneRenderer, first) == 0x14 && offsetof(SceneRenderer, spotlight) == 0x20 &&
     offsetof(SceneRenderer, choices) == 0x24 && offsetof(SceneRenderer, fourth) == 0x30 &&
     offsetof(SceneRenderer, cursor) == 0x38 && offsetof(SceneRenderer, model) == 0x40 &&
     offsetof(RenderRecordNode, frame) == 0x10 && sizeof(SceneDrawState) == 0x50) ? 1 : -1];

extern SceneOwner *D_0047081C;
extern f32 D_004703BC;
extern s32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern void flush_render_queue_records(void);
extern void FUN_00133b50(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(RenderRecordNode *);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void load_default_render_state_record(RenderStateRecord *);
extern void update_render_state_record(const RenderStateRecord *);
extern void apply_render_position_vector(const f32 *);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern void *memcpy_00125740(void *, const void *, s32);

static inline void clear_node_list(u8 *p, u32 left)
{
    D_00470238 = 0;
    if (p != 0) {
        do {
            *p = 0;
            --left;
            ++p;
        } while (left != 0);
    }
}

void FUN_002811d0(u8 *arg)
{
    SceneRenderer *scene = (SceneRenderer *)arg;
    SceneOwner *owner = D_0047081C;
    RenderRecordNode *node;
    u8 *resource;
    s32 i, model_index, reset_index, choice_index;
    s16 track;
    s16 extra;

    flush_render_queue_records();
    FUN_00133b50(0, 0);
    resource = owner->resource;
    D_00470704 = resource;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x6000);
    D_00470238=0;
    {
    u32 defaults_source, defaults_copy;
    SceneSample position;
    RenderRecordNode *nodes[5]={0};
    SceneDrawState draw;
    SceneSample choice_sample, spotlight_sample;
    nodes[0] = scene->first;
    nodes[1] = scene->second;
    nodes[2] = scene->third;
    nodes[3] = scene->fourth;
    nodes[4] = scene->fifth;
    for (i = 0; i < 5; ++i) {
        node = nodes[i];
        if (node != 0) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
        }
    }

    load_default_render_state_record(0);
    push_render_state_record(0);
    node = scene->third;
    if (node != 0) {
        sample_render_track_c_from_segment_chain(node->context, position.field, -1, node->frame);
        apply_render_position_vector(position.field);
    }
    node = scene->static_node;
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
    for (model_index = 0; model_index < 7; ++model_index) {
        node = scene->model[model_index];
        if (node != 0) {
            push_render_state_record(0);
            sample_render_track_c_from_segment_chain(owner->bank->timeline[16 + model_index], position.field, -1, 20.0f);
            apply_render_position_vector(position.field);
            advance_render_animation_node(node, 1.0f);
            pop_render_state_record();
            collect_render_queue_records(node);
        }
    }
    pop_render_state_record();

    if (scene->mode != scene->previous_mode) {
        scene->previous_mode = scene->mode;
        for (reset_index = 0; reset_index < 3; ++reset_index) {
            node = scene->choices[reset_index];
            if (node != 0)
                node->frame = D_004703BC;
        }
    }
    load_default_render_state_record((RenderStateRecord *)&draw);
    defaults_source = 0;
    memcpy_00125740(&defaults_copy, &defaults_source, sizeof(defaults_source));
    push_render_state_record(0);
    update_render_state_record((const RenderStateRecord *)&draw);

    for (choice_index = 0; choice_index < 3; ++choice_index) {
        node = scene->choices[choice_index];
        if (node != 0) {
            f32 gain;
            switch (scene->mode) {
                case 0: return;
                case 1: track = scene->side ? 0x25 : 0x1F; break;
                case 2: track = -1; break;
                case 3: track = scene->side ? 0x27 : 0x20; break;
                case 4: track = scene->side ? 0x26 : 0x1E; break;
                default: break;
            }
            if (track != -1) {
                sample_render_track_c_from_segment_chain(owner->bank->timeline[track], choice_sample.field, -1, node->frame);
                draw.field[0] = choice_sample.field[0];
                draw.field[1] = choice_sample.field[1];
                draw.field[2] = choice_sample.field[2];
                draw.field[3] = choice_sample.field[3];
                sample_render_track_d_from_segment_chain(node->frame, owner->bank->timeline[track],
                                                         &draw.field[4], -1);
                sample_render_effect_scale_from_segment_chain(node->frame, owner->bank->timeline[track],
                                                               &draw.field[12], -1);
            }
            push_render_state_record(0);
            gain = scene->selected == choice_index ? 1.0f : 0.5f;
            draw.field[6] = gain;
            draw.field[5] = gain;
            draw.field[4] = gain;
            update_render_state_record((const RenderStateRecord *)&draw);
            advance_render_animation_node(node, 1.0f);
            pop_render_state_record();
            collect_render_queue_records(node);
        }
    }

    load_default_render_state_record((RenderStateRecord *)&draw);
    node = scene->spotlight;
    if (node != 0) {
        switch (scene->mode) {
            case 0: return;
            case 1: extra = scene->side ? 0x25 : 0x1F; break;
            case 2: extra = -1; break;
            case 3: extra = scene->side ? 0x27 : 0x20; break;
            case 4: extra = scene->side ? 0x26 : 0x1E; break;
            default: break;
        }
        if (extra != -1) {
            sample_render_track_c_from_segment_chain(owner->bank->timeline[extra], spotlight_sample.field, -1, node->frame);
            draw.field[0] = spotlight_sample.field[0];
            draw.field[1] = spotlight_sample.field[1];
            draw.field[2] = spotlight_sample.field[2];
            draw.field[3] = spotlight_sample.field[3];
            sample_render_track_d_from_segment_chain(node->frame, owner->bank->timeline[extra],
                                                     &draw.field[4], -1);
            sample_render_effect_scale_from_segment_chain(node->frame, owner->bank->timeline[extra],
                                                           &draw.field[12], -1);
        }
        push_render_state_record(0);
        update_render_state_record((const RenderStateRecord *)&draw);
        advance_render_animation_node(node, 1.0f);
        pop_render_state_record();
        collect_render_queue_records(node);
    }

    node = scene->cursor;
    if (node != 0) {
        s16 marker = scene->side ? 0x28 : 0x21;
        load_default_render_state_record((RenderStateRecord *)&draw);
        push_render_state_record(0);
        sample_render_track_c_from_segment_chain(owner->bank->timeline[marker + scene->selected], position.field, -1, 0.0f);
        draw.field[0] = position.field[0];
        draw.field[1] = position.field[1];
        draw.field[2] = position.field[2];
        draw.field[3] = position.field[3];
        update_render_state_record((const RenderStateRecord *)&draw);
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
        pop_render_state_record();
    }
    pop_render_state_record();
    }
}
