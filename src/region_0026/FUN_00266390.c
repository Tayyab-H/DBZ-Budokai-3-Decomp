#include "m2c_prelude.h"
#include "render_effect_sampler.h"
#include <stddef.h>

typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x1C];
    void **tracks;
} PanelRenderBank;
typedef struct {
    PanelRenderBank *bank;
    u8 pad04[0x50];
    RenderRecordNode *lead;
    RenderRecordNode *overlay;
    RenderRecordNode *items[7];
    RenderRecordNode *marker;
    RenderRecordNode *footer;
    u8 pad80[8];
    RenderRecordNode *caption;
    u8 pad8C[8];
    u16 mode;
    u8 selected;
    u8 count;
    u8 pad98;
    u8 marker_first_track;
    u8 pad9A[2];
    f32 clock;
} PanelRenderOwner;
typedef char verify_items_offset[(offsetof(PanelRenderOwner, items) == 0x5C) ? 1 : -1];
typedef char verify_marker_offset[(offsetof(PanelRenderOwner, marker) == 0x78) ? 1 : -1];
typedef char verify_caption_offset[(offsetof(PanelRenderOwner, caption) == 0x88) ? 1 : -1];
typedef char verify_mode_offset[(offsetof(PanelRenderOwner, mode) == 0x94) ? 1 : -1];
typedef char verify_clock_offset[(offsetof(PanelRenderOwner, clock) == 0x9C) ? 1 : -1];

typedef struct { float x, y, z, w; } Vector;
typedef unsigned __int128 Quad;
typedef struct { Quad a, b; } Pair;
typedef struct { Vector d, e; } Tail;
typedef struct { Vector a; Pair pair; Tail tail; } Record;
typedef union { Record record; f32 words[20]; } RecordStorage;
typedef struct { Quad b, c; } PushPair;
typedef struct { Vector a; PushPair pair; Vector d, e; } RenderStateRecord;

extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void load_default_render_state_record(Record *);
extern void pop_render_state_mask(void);
extern void pop_render_state_record(void);
extern void push_render_state_mask(s32, s32);
extern void push_render_state_record(const RenderStateRecord *);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void update_render_state_record(f32 *);
extern f32 D_004703BC;

void FUN_00266390(PanelRenderOwner *owner)
{
    RecordStorage state;
    f32 item_track[8];
    f32 first[8];
    f32 tint;
    s32 base_track = -1;
    RenderRecordNode *lead = owner->lead;
    RenderRecordNode *node_at_entry = owner->overlay;
    RenderRecordNode *marker = owner->marker;
    RenderRecordNode *footer = owner->footer;
    RenderRecordNode *caption = owner->caption;
    s32 i;
    RenderRecordNode *node;
    s32 track;

    if (lead) {
        advance_render_animation_node(lead, 1.0f);
        collect_render_queue_records((u8 *)lead);
    }
    if (node_at_entry) {
        advance_render_animation_node(node_at_entry, 1.0f);
        collect_render_queue_records((u8 *)node_at_entry);
    }
    switch (owner->mode) {
    case 2:
    case 3:
        base_track = 0x2F;
        break;
    case 4:
        base_track = 0x30;
        break;
    case 5:
        base_track = 0x31;
        break;
    }
    i = 0;
    if (i < (s32)owner->count) {
        do {
            node = owner->items[i];
            if (node) {
                if (owner->mode == 5) {
                    if (i == owner->selected)
                        track = 0x31;
                    else
                        track = 0x30;
                } else {
                    track = base_track;
                }
                load_default_render_state_record(&state.record);
                push_render_state_record(0);
                if (base_track != -1) {
                    sample_render_track_c_from_segment_chain(owner->clock, owner->bank->tracks[track], item_track, -1);
                    state.words[0] = item_track[0];
                    state.words[1] = item_track[1];
                    state.words[2] = item_track[2];
                    state.words[3] = item_track[3];
                    sample_render_track_d_from_segment_chain(owner->clock, owner->bank->tracks[track], &state.words[4], -1);
                    sample_render_effect_scale_from_segment_chain(owner->clock, owner->bank->tracks[track], &state.words[12], -1);
                }
                if (owner->selected == i)
                    tint = 1.0f;
                else
                    tint = 0.5f;
                state.words[6] = tint;
                state.words[5] = tint;
                state.words[4] = tint;
                update_render_state_record(state.words);
                push_render_state_mask(0, -1);
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records((u8 *)node);
                pop_render_state_record();
                pop_render_state_mask();
            }
            ++i;
        } while (i < owner->count);
    }
    owner->clock += D_004703BC;
    if (marker) {
        load_default_render_state_record(&state.record);
        push_render_state_record(0);
        sample_render_track_c_from_segment_chain(0.0f, owner->bank->tracks[owner->marker_first_track + owner->selected], first, -1);
        state.words[0] = first[0];
        state.words[1] = first[1];
        state.words[2] = first[2];
        state.words[3] = first[3];
        update_render_state_record(state.words);
        sample_render_track_c_from_segment_chain(owner->clock, owner->bank->tracks[base_track], first, -1);
        state.words[0] = first[0];
        state.words[1] = first[1];
        state.words[2] = first[2];
        state.words[3] = first[3];
        sample_render_track_d_from_segment_chain(owner->clock, owner->bank->tracks[base_track], &state.words[4], -1);
        sample_render_effect_scale_from_segment_chain(owner->clock, owner->bank->tracks[base_track], &state.words[12], -1);
        update_render_state_record(state.words);
        advance_render_animation_node(marker, 1.0f);
        collect_render_queue_records((u8 *)marker);
        pop_render_state_record();
    }
    if (footer) {
        advance_render_animation_node(footer, 1.0f);
        collect_render_queue_records((u8 *)footer);
    }
    if (caption) {
        advance_render_animation_node(caption, 1.0f);
        collect_render_queue_records((u8 *)caption);
    }
}
