#include "m2c_prelude.h"
#include <stdint.h>
typedef struct MovieSlot {
    s32 slot;
    s16 requested;
    s16 last;
} MovieSlot;
typedef struct MovieTask {
    u8 pad00[0x1C];
    uintptr_t callback;
    u8 pad20[0x10];
    MovieSlot movie;
} MovieTask;
typedef union MovieFrames {
    struct { s32 words[12]; f32 tail; } parts;
    s32 values[13];
} MovieFrames;
extern const MovieFrames D_004534C0;
extern void FUN_00286fd0(u8 *);
extern s32 query_sofdec_playback_state(s32);
extern s32 set_sofdec_playback_frame_parameters(s32, s32, s32);
extern void destroy_sofdec_playback_slot(s32);

void FUN_00286e70(MovieTask *task)
{
    MovieFrames frames;
    MovieSlot *movie = &task->movie;
    frames = D_004534C0;
    if (movie->slot >= 0) {
        switch (query_sofdec_playback_state(movie->slot)) {
        case 0:
        case 3:
            if (movie->requested >= 0)
                set_sofdec_playback_frame_parameters(movie->slot, frames.values[movie->requested], -1);
            movie->last = movie->requested;
            break;
        case 1:
            break;
        case 2:
            if (movie->requested >= 0 && movie->requested == movie->last)
                break;
            if (movie->slot >= 0)
                destroy_sofdec_playback_slot(movie->slot);
            movie->slot = -1;
            task->callback = FUN_00286fd0 == 0 ? 0 : (uintptr_t)FUN_00286fd0;
            break;
        case -1:
        case 4:
            if (movie->slot >= 0)
                destroy_sofdec_playback_slot(movie->slot);
            movie->slot = -1;
            task->callback = FUN_00286fd0 == 0 ? 0 : (uintptr_t)FUN_00286fd0;
            break;
        }
    }
}
