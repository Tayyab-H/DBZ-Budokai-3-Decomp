#include "m2c_prelude.h"
typedef struct Task Task;
typedef void (*TaskCallback)(Task *);
typedef struct { s32 slot; s16 selected,applied; } Playback;
struct Task { u8 pad0[0x1c]; TaskCallback callback; u8 pad20[0x10]; Playback playback; };
typedef union {
    struct { unsigned __int128 first,second,third; f32 last; } init;
    s32 frames[13];
    struct { s32 words[13]; } payload;
} FrameTable;
extern const FrameTable D_00456DD0;
extern s32 query_sofdec_playback_state(s32);
extern void set_sofdec_playback_frame_parameters(s32,s32,s32);
extern void destroy_sofdec_playback_slot(s32);
extern void FUN_002e5600(Task *);
void FUN_002e54a0(Task *task)
{
    FrameTable table;
    Playback *state=&task->playback;
    TaskCallback cb;
    table.payload=D_00456DD0.payload;
    if (state->slot<0) return;
    /* The movie driver returns -1 through 4; normalize to the six dispatch slots. */
    switch (query_sofdec_playback_state(state->slot)) {
    case 0:
    case 3:
        if (state->selected>=0)
            set_sofdec_playback_frame_parameters(state->slot,table.frames[state->selected],-1);
        state->applied=state->selected;
        break;
    case 2:
        if (state->selected>=0 && state->selected==state->applied)
            break;
        if (state->slot>=0)
            destroy_sofdec_playback_slot(state->slot);
        state->slot=-1;
        cb=FUN_002e5600;
        task->callback=cb==0?0:cb;
        break;
    case -1:
    case 4:
        if (state->slot>=0)
            destroy_sofdec_playback_slot(state->slot);
        state->slot=-1;
        cb=FUN_002e5600;
        task->callback=cb==0?0:cb;
        break;
    case 1:
    default:
        break;
    }
}
