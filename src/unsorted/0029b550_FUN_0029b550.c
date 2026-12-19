#include "m2c_prelude.h"
#include <stddef.h>

/* Canonical scheduler record (src/dot_verified/00144fc0_register_tcb.c, src/include/chooser_tcb.h).
 * The gallery steps are its frame callbacks: 29C110 -> 29BA80 <-> 29B550 <-> 29B290. */
typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

/* One 0xB8-byte controller record per port (owner D_00492FC0; see 001ac670/001ac240). */
typedef struct {
    u8 pad00[0x0E];
    u16 pressed;
    u8 pad10[2];
    u16 repeat;
    u8 pad14[0x5A];
    u16 alt_pressed;
    u8 pad70[2];
    u16 alt_repeat;
    u8 pad74[0x44];
} PadRecord;

/* 42 stock rows: unlock flag index (-1: per-entry flags), second id, entry count. */
typedef struct {
    s16 unlock_index;
    s16 second_id;
    s32 count;
} GalleryGroup;

typedef struct GalleryPreview GalleryPreview;
typedef struct {
    u8 pad00[0x10];
    u8 transition[0x48];
    GalleryPreview *preview;
    u8 pad5C[8];
    void *transition_parts[3];
    u8 pad70[0x44];
    s32 group;
    s32 entry;
    u8 padBC[4];
    u8 unavailable_preview[0x10];
    s32 movie_slot;
    s32 movie_state;
} GalleryState;

/* Read by create_sofdec_playback_slot (src/dot_verified/001427d0_*.c) as s32 words plus a u16
 * at +0x20. +0x18 is a signed buffer address or -1 (allocate width * height * 4 internally). */
typedef struct {
    s32 setup_word_00;
    s32 player_word_04;
    s32 player_word_08;
    s32 image_width_0c;
    s32 image_height_10;
    s32 player_word_14;
    s32 image_buffer_or_auto_18;
    s32 setup_word_1c;
    u16 image_format_20;
} GalleryMovieInput;

typedef struct {
    u64 leading[2];
    u64 trailing;
} GalleryTransitionDefault;

typedef char PadRecordSize[(sizeof(PadRecord) == 0xB8 && offsetof(PadRecord, alt_repeat) == 0x72) ? 1 : -1];
typedef char GalleryGroupSize[(sizeof(GalleryGroup) == 8 && offsetof(GalleryGroup, count) == 4) ? 1 : -1];
typedef char GalleryPreviewOffset[(offsetof(GalleryState, preview) == 0x58) ? 1 : -1];
typedef char GalleryGroupOffset[(offsetof(GalleryState, group) == 0xB4) ? 1 : -1];
typedef char GalleryMovieOffset[(offsetof(GalleryState, movie_slot) == 0xD0) ? 1 : -1];
typedef char GalleryMovieInputFormat[(offsetof(GalleryMovieInput, image_format_20) == 0x20) ? 1 : -1];
typedef char GalleryCallbackOffset[(offsetof(tcb_record, frame_callback) == 0x1C) ? 1 : -1];

/* Optional result word: written only when non-null; returns 0, -1 or -2. */
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_0028eb80(void *, s32);
void FUN_0028eb90(void *, f32, f32);
void FUN_0028ec80(void *, void *, void *, void *, void *, s32, s32, s32);
s32 audio_routes_all_report_state_0_or_5(s32);
void cleanup_audio_routes(s32);
/* Returns the slot index, -1 (no free slot) or -2 (player creation failed). */
s32 create_sofdec_playback_slot(u8 *);
s32 request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
s32 set_sofdec_playback_path(s32, const char *, s32);
void FUN_0029b290(tcb_record *);
void FUN_0029ba80(tcb_record *);

extern const GalleryGroup D_00453F10[];
typedef union { s32 resource_id; const char *movie_path; } GalleryEntry;
extern const GalleryEntry *const D_00454060[];
extern const GalleryTransitionDefault D_00454200;
extern const GalleryMovieInput D_00454220;
extern PadRecord D_00492FC0[];
extern s8 D_004B4B63[];
extern u32 D_004DFAEC[];
extern u8 D_004DFB19[], D_004DFD56[];
extern f32 D_004E0610[], D_004E0614[];
extern u32 D_0046FD5C;
extern GalleryState *D_004708BC;

static inline void gallery_play_cue(s32 cue)
{
    FUN_00143f20(0, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f))
        FUN_00143d60(0, 0, cue, NULL);
}

static inline u32 gallery_available(s32 group, s32 entry)
{
    s16 first = D_00453F10[group].unlock_index;
    if (first != -1)
        return D_004DFB19[first];
    if (group == 0x28)
        return D_004DFAEC[0] & (1u << entry);
    if (group == 0x29)
        return D_004DFD56[entry];
    return 0;
}

void FUN_0029b550(tcb_record *task)
{
    GalleryState *initial = D_004708BC;
    s32 entry;
    s32 count;
    s32 group;
    s32 port;
    u32 buttons;
    s32 repeats;
    s32 next;
    GalleryState *live;
    port = D_004B4B63[0];
    group = initial->group;
    entry = initial->entry;
    buttons = D_00492FC0[port].pressed;
    repeats = D_00492FC0[port].repeat | D_00492FC0[port].alt_repeat;
    count = D_00453F10[group].count;

    if (audio_routes_all_report_state_0_or_5(1))
        set_audio_route_gain(0, D_004E0610[0]);

    if ((buttons & 0x1000) ||
        ((D_00492FC0[D_004B4B63[0]].pressed | D_00492FC0[D_004B4B63[0]].alt_pressed) & 0x10)) {
        GalleryTransitionDefault config = D_00454200;
        live = D_004708BC;
        FUN_0028ec80(live->transition, &live->transition_parts[0], &live->transition_parts[1],
                     &live->transition_parts[2], &config, 0x8000, 0x10000, 0x200000);
        gallery_play_cue(2);
        task->frame_callback = FUN_0029ba80 == 0 ? 0 : FUN_0029ba80;
        return;
    }

    if (buttons & 0x4000) {
        if (gallery_available(group, entry) == 0) {
            gallery_play_cue(6);
            return;
        }
        if (group != 0x29) {
            set_audio_route_gain(0, 0.5f * D_004E0610[0]);
            request_audio_resource_on_route(1, D_00454060[group][entry].resource_id, 0);
        } else {
            cleanup_audio_routes(0);
            cleanup_audio_routes(1);
            if (D_004708BC->movie_slot < 0) {
                GalleryMovieInput config = D_00454220;
                config.setup_word_1c = (s32)D_0046FD5C;
                D_004708BC->movie_slot = create_sofdec_playback_slot((u8 *)&config);
            }
            D_004708BC->movie_state = 0;
            /* The signed create status is forwarded unchanged, as the original does. */
            set_sofdec_playback_path(D_004708BC->movie_slot,
                                     D_00454060[group][entry].movie_path, 1);
            task->frame_callback = FUN_0029b290 == 0 ? 0 : FUN_0029b290;
            return;
        }
        return;
    }

    switch (repeats & 0xA0) {
        case 0x80:
            next = (entry - 1 + count) % count;
            break;
        case 0x20:
            next = (entry + 1) % count;
            break;
        default:
            return;
    }
    gallery_play_cue(2);
    FUN_0028eb90(D_004708BC->preview, (f32)next, 0.0f);
    if (gallery_available(group, next) == 0) {
        live = D_004708BC;
        /* The accepted FUN_0028eb80 takes the preview record address as an s32 word. */
        FUN_0028eb80(live->preview, (s32)live->unavailable_preview);
    } else {
        FUN_0028eb80(D_004708BC->preview, 0);
    }
    D_004708BC->entry = next;
}
