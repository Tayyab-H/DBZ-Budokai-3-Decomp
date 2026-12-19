#include "m2c_prelude.h"

typedef struct {
    s16 time;
    s8 value;
    s8 selector;
} ShortSearchKey;

typedef struct {
    s32 field00;
    s32 count;
    s32 field08;
    const ShortSearchKey *keys;
} ShortSearchTrack;

s32 find_short_time_track_segment(f32 time, const void *track_data, s32 cursor)
{
    const ShortSearchTrack *track = (const ShortSearchTrack *)track_data;

    s32 index;

    if (time < 1.0f) {
        return 0;
    }

    if (cursor == -1) {
        s32 count = track->count;
        s32 span;

        cursor = count >> 1;
        span = (s32)((u32)count + 1u) >> 1;
        if (span > 1) {
            const ShortSearchKey *keys = track->keys;
            do {
                if ((f32)keys[cursor].time <= time) {
                    cursor += span >> 1;
                } else {
                    cursor -= span >> 1;
                }
                span = (s32)((u32)span + 1u) >> 1;
            } while (span > 1);
        }

        if ((f32)track->keys[cursor].time <= time) {
            index = cursor;
            goto done;
        } else {
            index = cursor - 1;
            goto done;
        }
    } else {
        const ShortSearchKey *keys = track->keys;
        const ShortSearchKey *key;
        s32 last;
    next_key:
        key = &keys[cursor];
        if (!((f32)key[0].time <= time))
            goto previous;
        if (!((f32)key[1].time <= time))
            index = cursor;
        else {
            goto forward_next;
        }
        goto done;
    forward_next:
        cursor++;
        goto bounds;
    previous:
        cursor--;
    bounds:
        if (cursor <= 0) {
            cursor = 0;
            index = cursor;
            goto done;
        }
        last = track->count - 1;
        if (cursor < last)
            goto next_key;
        index = last;
    }
done:
    return index;
}
