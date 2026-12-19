#include "m2c_prelude.h"

typedef struct MotionWordKey { s32 time; s32 value[3]; } MotionWordKey;
typedef struct MotionWordTrack { s32 header[2]; s32 count; } MotionWordTrack;

s32 find_motion_word_track_segment(MotionWordTrack *arg0, s32 arg1, f32 fparg0)
{
    s32 var_a1 = arg1;
    s32 step;
    s32 index;
    if (fparg0 < 1.0f) return 0;
    if (var_a1 == -1) {
        index = arg0->count >> 1;
        step = (((volatile MotionWordTrack *)arg0)->count + 1) >> 1;
        while (step >= 2) {
            if ((f32)((const MotionWordKey *)((const u8 *)arg0 + 0xC))[index].time <= fparg0)
                index += step >> 1;
            else
                index -= step >> 1;
            step = (step + 1) >> 1;
        }
        if (!((f32)((const MotionWordKey *)((const u8 *)arg0 + 0xC))[index].time <= fparg0)) index -= 1;
        goto done;
    }
    do {
        if ((f32)((const MotionWordKey *)((const u8 *)arg0 + 0xC))[var_a1].time <= fparg0) {
            if (!((f32)((MotionWordKey *)((u8 *)arg0 + 0x1C))[var_a1].time <= fparg0))
                return var_a1;
            var_a1 += 1;
        } else {
            var_a1 -= 1;
        }
        if (var_a1 <= 0) return 0;
    } while (var_a1 < arg0->count - 1);
    index = ((volatile MotionWordTrack *)arg0)->count - 1;
    done:
    return index;
}
