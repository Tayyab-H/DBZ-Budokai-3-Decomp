#include "m2c_prelude.h"

typedef struct MotionShortKey { s16 time; s16 value[3]; } MotionShortKey;
typedef struct MotionShortTrack { s32 header[2]; s32 count; MotionShortKey keys[1]; } MotionShortTrack;

s32 find_motion_short_track_segment(MotionShortTrack *arg0, s32 arg1, f32 fparg0)
{
    s32 var_a1 = arg1;
    s32 step;
    s32 index;
    if (fparg0 < 1.0f) return 0;
    if (var_a1 == -1) {
        index = arg0->count >> 1;
        step = (((volatile MotionShortTrack *)arg0)->count + 1) >> 1;
        while (step >= 2) {
            if ((f32)arg0->keys[index].time <= fparg0)
                index += step >> 1;
            else
                index -= step >> 1;
            step = (step + 1) >> 1;
        }
        if (!((f32)arg0->keys[index].time <= fparg0)) index -= 1;
        goto done;
    }
    do {
        if ((f32)arg0->keys[var_a1].time <= fparg0) {
            if (!((f32)((MotionShortKey *)((u8 *)arg0 + 0x14))[var_a1].time <= fparg0))
                return var_a1;
            var_a1 += 1;
        } else {
            var_a1 -= 1;
        }
        if (var_a1 <= 0) return 0;
    } while (var_a1 < arg0->count - 1);
    index = ((volatile MotionShortTrack *)arg0)->count - 1;
    done:
    return index;
}
