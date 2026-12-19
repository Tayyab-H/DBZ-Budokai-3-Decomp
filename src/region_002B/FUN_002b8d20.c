#include "m2c_prelude.h"

typedef struct {
    s32 a[2];
} SmallCues;
typedef struct {
    s32 a[12];
} LargeCues;
typedef struct {
    u8 pad00[0x54];
    void *cue_node;
    s32 audio_route;
    u8 cue_phase, screen, selected;
    u8 pad5F[2];
    s8 transition;
    u8 pad62;
    u8 alternate_side;
    u8 pad64[4];
    f32 countdown;
} SelectionState;

typedef union {
    void (*regular)(void *);
    void (*selection)(u8 *);
} Callback;
typedef struct {
    u8 pad00[0x1C];
    Callback callback;
    u8 pad20[0x10];
    SelectionState *state;
} SelectionTask;

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_001f0810(s32, s32);
extern void FUN_001f0830(s32, s32);
extern void FUN_00280690(void);
extern void FUN_002b5fd0(u64, s32);
extern void FUN_002b7690(u8 *);
extern void FUN_002b7a60(void *);
extern void FUN_002c0490(void *, s64);
extern void cleanup_audio_routes(s32);
extern void flush_render_queue_records(void);
extern s32 get_audio_route_state(s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_002b8b50(u8 *);
extern void FUN_002b8c20(void *);
extern void FUN_002b8c70(void *);

extern SmallCues D_00470110;
extern LargeCues D_00455370;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0047090C;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[], D_00493032[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[], D_004E0618[];

#define PLAY_CUE(cue) do { \
    FUN_00143f20(0, 0, D_004E0614[0]); \
    if (!(D_004E0614[0] <= 0.0f)) \
        FUN_00143d60(0, 0, (cue), 0); \
} while (0)

void FUN_002b8d20(u8 *arg)
{
    SelectionTask *task = (SelectionTask *)arg;
    SelectionState *state = task->state;
    s32 offset, flags, base, cue;
    Callback callback;
    u8 *header;

    if (*(u16 *)((u8 *)D_00492FCE + D_004B4B63[0] * 0xB8) & 1)
        FUN_002b5fd0(0x0080004000040000ULL, 3);
    offset = D_004B4B63[0] * 0xB8;
    flags = *(u16 *)((u8 *)D_00492FCE + offset);
    if (flags & 0x4000) {
        PLAY_CUE(3);
        switch (state->selected) {
        case 0:
            state->screen = 4;
            state->transition = 5;
            state->countdown = 35.0f;
            state->alternate_side = (D_00492FCE[0] & 0x4000) != 0 ? 0 : 2;
            FUN_002b7a60(state);
            FUN_00280690();
            callback.regular = FUN_002b8c70;
            task->callback.regular = callback.regular == 0 ? 0 : callback.regular;
            break;
        case 1:
            state->transition = 4;
            state->countdown = 20.0f;
            callback.selection = FUN_002b8b50;
            task->callback.selection = callback.selection == 0 ? 0 : callback.selection;
            break;
        }
        cleanup_audio_routes(state->audio_route);
    } else if (flags & 0x1000) {
        PLAY_CUE(5);
        state->screen = 5;
        state->transition = 6;
        cleanup_audio_routes(state->audio_route);
        FUN_002b7a60(state);
        FUN_002c0490(state->cue_node, -1);
        FUN_001f0830(5, 0);
        FUN_001f0810(10, 0);
        callback.regular = FUN_002b8c20;
        task->callback.regular = callback.regular == 0 ? 0 : callback.regular;
    } else if ((*(u16 *)((u8 *)D_00492FD2 + offset) | *(u16 *)((u8 *)D_00493032 + offset)) & 0x50) {
        SmallCues small;
        LargeCues large;
        PLAY_CUE(2);
        state->selected = ~state->selected & 1;
        small = D_00470110;
        large = D_00455370;
        base = 0;
        if (state->screen < 3) {
            cue = small.a[state->selected];
        } else {
            base = 3;
            cue = large.a[state->selected];
        }
        state->audio_route = request_audio_resource_on_route(1, cue | 0x20000, 0);
        set_audio_route_gain(state->audio_route, D_004E0618[0]);
        set_audio_route_state(state->audio_route, 0);
        state->cue_phase = state->selected + base + 1;
        FUN_002c0490(state->cue_node, (s16)(state->selected + 1));
    }

    header = *(u8 **)(D_0047090C + 0xC);
    D_00470704 = (s32)header;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x1000);
    D_00470238 = 0;
    FUN_002b7690((u8 *)state);
    flush_render_queue_records();

    if (state->cue_phase == 0 && get_audio_route_state(state->audio_route) == 5) {
        SmallCues small;
        LargeCues large;
        FUN_002c0490(state->cue_node, (s16)(state->selected + 1));
        small = D_00470110;
        large = D_00455370;
        base = 0;
        if (state->screen < 3) {
            cue = small.a[state->selected];
        } else {
            base = 3;
            cue = large.a[state->selected];
        }
        state->audio_route = request_audio_resource_on_route(1, cue | 0x20000, 0);
        set_audio_route_gain(state->audio_route, D_004E0618[0]);
        set_audio_route_state(state->audio_route, 0);
        state->cue_phase = state->selected + base + 1;
    }
}
