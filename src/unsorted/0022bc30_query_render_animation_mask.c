#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u32 flags;
    u16 unused4;
    s16 end_first;
    union {
        u32 loaded;
        struct { u16 unused8; s16 end_second; } time;
    } at8;
    u16 unusedC;
    s16 end_third;
    u32 loaded10;
    u32 unused14;
    u32 loaded18;
    u32 unused1C;
    u32 loaded20;
    u32 unused24;
    u32 loaded28;
} AnimationTrack;
typedef struct AnimationTimeline {
    u32 unused0;
    const AnimationTrack *part4;
    const AnimationTrack *part8;
    const AnimationTrack *partC;
    const AnimationTrack *part10;
    u32 unused14;
    const struct AnimationTimeline *next;
    s32 duration;
} AnimationTimeline;
typedef char CheckTrackSecond[(offsetof(AnimationTrack, at8.time.end_second) == 0xA) ? 1 : -1];
typedef char CheckTrackThird[(offsetof(AnimationTrack, end_third) == 0xE) ? 1 : -1];
typedef char CheckTrackLast[(offsetof(AnimationTrack, loaded28) == 0x28) ? 1 : -1];
typedef char CheckTimelineNext[(offsetof(AnimationTimeline, next) == 0x18) ? 1 : -1];
typedef char CheckTimelineDuration[(offsetof(AnimationTimeline, duration) == 0x1C) ? 1 : -1];

s32 query_render_animation_mask(void *record, f32 frame)
{
    const AnimationTimeline *timeline = (const AnimationTimeline *)record;
    const AnimationTimeline *next;
    const AnimationTrack *track;
    s32 mask = 0;
    s32 bit;

    if (timeline != 0) {
        next = timeline->next;
        while (next != 0) {
            f32 duration = (f32)timeline->duration;
            if (!(duration <= frame))
                break;
            timeline = next;
            next = next->next;
            frame -= duration;
        }

        /* The first two track records each contribute two flags. */
        track = timeline->part4;
        if (track == 0 || track->loaded10 == 0) goto absent_0;
        if ((track->flags & 1)) { bit = 0; goto combined_0; }
        if ((f32)track->end_first <= frame) goto absent_0;
        bit = 0;
        goto combined_0;
absent_0:
        bit = 0x04;
combined_0:
        mask |= bit;

        if (track == 0 || track->loaded18 == 0) goto absent_1;
        if ((track->flags & 2)) { bit = 0; goto combined_1; }
        if ((f32)track->at8.time.end_second <= frame) goto absent_1;
        bit = 0;
        goto combined_1;
absent_1:
        bit = 0x01;
combined_1:
        mask |= bit;

        track = timeline->part8;
        if (track == 0 || track->loaded18 == 0) goto absent_2;
        if ((track->flags & 2)) { bit = 0; goto combined_2; }
        if ((f32)track->at8.time.end_second <= frame) goto absent_2;
        bit = 0;
        goto combined_2;
absent_2:
        bit = 0x02;
combined_2:
        mask |= bit;

        if (track == 0 || track->loaded10 == 0) goto absent_3;
        if ((track->flags & 1)) { bit = 0; goto combined_3; }
        if ((f32)track->end_first <= frame) goto absent_3;
        bit = 0;
        goto combined_3;
absent_3:
        bit = 0x08;
combined_3:
        mask |= bit;

        {
            /* The third record supplies a separate three-bit group. */
            const AnimationTrack *group = timeline->partC;
            s32 extra = 0;
            if (group == 0 || group->loaded20 == 0) goto absent_4;
            if ((group->flags & 2)) { bit = 0; goto combined_4; }
            if ((f32)group->at8.time.end_second <= frame) goto absent_4;
            bit = 0;
            goto combined_4;
absent_4:
            bit = 0x10;
combined_4:
            extra |= bit;

            if (group == 0 || group->loaded28 == 0) goto absent_5;
            if ((group->flags & 4)) { bit = 0; goto combined_5; }
            if ((f32)group->end_third <= frame) goto absent_5;
            bit = 0;
            goto combined_5;
absent_5:
            bit = 0x20;
combined_5:
            extra |= bit;

            if (group == 0 || group->loaded18 == 0) goto absent_6;
            if ((group->flags & 1)) goto combined_6;
            if ((f32)group->end_first <= frame)
                extra |= 0x40;
            goto combined_6;
absent_6:
            extra |= 0x40;
combined_6:

            mask |= extra;
        }
        /* The last track contributes one flag after combining the groups. */
        track = timeline->part10;
        if (track == 0 || track->at8.loaded == 0) goto absent_7;
        if ((track->flags & 1)) { bit = 0; goto combined_7; }
        if ((f32)track->end_first <= frame) goto absent_7;
        bit = 0;
        goto combined_7;
absent_7:
        bit = 0x80;
combined_7:
        mask |= bit;

    }
    return mask;
}
