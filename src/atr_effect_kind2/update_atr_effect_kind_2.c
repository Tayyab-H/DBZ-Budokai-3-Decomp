#include "m2c_prelude.h"
#include <stddef.h>

typedef struct AtrTrailPoint AtrTrailPoint;
typedef union { u128 quad; f32 f[4]; } AtrTrailVector;

struct AtrTrailPoint {
    AtrTrailVector position;
    AtrTrailVector endpoint;
    AtrTrailVector delta;
    f32 scale;
    AtrTrailPoint *newer, *older;
    s32 index;
};

typedef struct {
    AtrTrailPoint point[60];
    AtrTrailPoint head, tail;
} AtrTrailSlot;

typedef struct { u8 before5C[0x5C]; s32 point_limit; } AtrTrailRecord;
typedef struct {
    u8 before_mode[0xB9C];
    s32 mode;
    u8 before_submode[0x115C];
    s32 submode;
} AtrTrailActor;

typedef struct {
    AtrTrailRecord *record;
    u8 before0C[8];
    const AtrTrailVector *sample, *sample_end;
    AtrTrailActor *actor;
    u8 before20[8];
    f32 lifetime, scale;
    u8 before38[0x10];
    s16 flags;
    u8 before3E[4];
    s16 ring;
    s32 count;
    u8 before5C[0x18];
    s16 cursor, transform_index;
} AtrTrailCommand;

typedef struct {
    union { f32 t[4]; u32 word[4]; } knots;
    f32 component[6][4];
} AtrTrailCurve;
typedef struct {
    AtrTrailCurve curve;
    AtrTrailVector near_end[4], middle_end[4], far_end[4];
    AtrTrailVector near[4], middle[4], far[4];
    AtrTrailVector transformed;
} AtrTrailScratch;
typedef struct { u8 before88F0[0x88F0]; f32 frame_step; } AtrTrailClock;
typedef char AtrTrailLayout[(sizeof(AtrTrailPoint) == 0x40 &&
                            sizeof(AtrTrailSlot) == 0xF80 &&
                            offsetof(AtrTrailCommand, ring) == 0x3E &&
                            offsetof(AtrTrailCommand, cursor) == 0x5C &&
                            sizeof(AtrTrailCurve) == 0x70 &&
                            offsetof(AtrTrailActor, submode) == 0x1CFC &&
                            sizeof(AtrTrailScratch) == 0x200) ? 1 : -1];

extern AtrTrailSlot *D_00470130;
extern AtrTrailClock *D_00470570;
extern s8 D_004703F4;

extern void *memset_001258f8(void *, s32, u32);
extern f32 distance_between_xyz_points(const f32 *, const f32 *);
extern s32 sample_dual_keyframe_curve_points(f32, f32, f32, AtrTrailVector *, AtrTrailVector *, const AtrTrailCurve *);
extern void transform_atr_effect_reference_vector(s32, s32, u8 *, s32);
extern const AtrTrailVector D_00456400, D_00456410, D_00456420, D_00456430, D_00456440, D_00456450;

#define RECYCLE_TRAIL_HEAD(entry, head_node) do { \
    if ((entry)->newer && (entry) == (head_node)->newer) { \
        (head_node)->newer->newer->older = (head_node); \
        (head_node)->newer = (head_node)->newer->newer; \
    } \
    memset_001258f8((entry), 0, sizeof(*(entry))); \
} while (0)

#define INSERT_TRAIL_POINT(entry, before) do { \
    (entry)->newer = (before); \
    (entry)->older = (before)->older; \
    (before)->older = (entry); \
    (entry)->older->newer = (entry); \
} while (0)

static inline AtrTrailPoint *trail_head_for(s32 ring)
{
    return &D_00470130[ring].head;
}

#define ADVANCE_TRAIL(cmd, entry) do { \
    AtrTrailPoint *current_head = trail_head_for((cmd)->ring); \
    AtrTrailRecord *record = (cmd)->record; \
    s32 limit; \
    (entry)->scale = (cmd)->scale; \
    (entry)->index = (s32)(cmd)->cursor; \
    ++(cmd)->cursor; \
    ++(cmd)->count; \
    limit = record->point_limit; \
    if ((cmd)->count >= limit) { \
        (cmd)->count = limit; \
        (cmd)->cursor = (s16)current_head->newer->index; \
    } \
    if ((cmd)->count >= 60) { \
        (cmd)->count = 60; \
        (cmd)->cursor = (s16)current_head->newer->index; \
    } \
} while (0)

s32 update_atr_effect_kind_2(AtrTrailCommand *cmd)
{
    AtrTrailScratch scratch;
    s16 cursor = cmd->cursor;
    s16 flags = cmd->flags;
    s32 ring = cmd->ring;
    u32 bank_address = (u32)D_00470130 + (u32)ring * 0xF80u;
    AtrTrailSlot *slot = (AtrTrailSlot *)bank_address;
    AtrTrailPoint *entry = (AtrTrailPoint *)(bank_address + (u32)(s32)cursor * 0x40u);
    AtrTrailPoint *tail = (AtrTrailPoint *)(bank_address + 0xF40u);
    AtrTrailPoint *head = (AtrTrailPoint *)(bank_address + 0xF00u);
    s32 i;
    f32 distance_middle, distance_newest, distance_oldest, step;

    if (flags & 0x8000)
        return 1;

    RECYCLE_TRAIL_HEAD(entry, head);
    INSERT_TRAIL_POINT(entry, tail);
    if (cmd->actor->mode == 0x25) {
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456400,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            const AtrTrailVector *src = &scratch.transformed;
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456410,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            AtrTrailVector *dst = &entry->endpoint;
            const AtrTrailVector *src = &scratch.transformed;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
    } else if (cmd->actor->mode == 8) {
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456420,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            const AtrTrailVector *src = &scratch.transformed;
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456430,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            AtrTrailVector *dst = &entry->endpoint;
            const AtrTrailVector *src = &scratch.transformed;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
    } else if (cmd->actor->submode == 0x26) {
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456440,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            const AtrTrailVector *src = &scratch.transformed;
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        transform_atr_effect_reference_vector((s32)(u32)&scratch.transformed, (s32)(u32)&D_00456450,
                                              (u8 *)cmd->actor, cmd->transform_index);
        {
            AtrTrailVector *dst = &entry->endpoint;
            const AtrTrailVector *src = &scratch.transformed;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
    } else if (cmd->actor->mode == 1) {
        {
            const AtrTrailVector *src = cmd->sample;
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            const AtrTrailVector *src = cmd->sample_end;
            AtrTrailVector *dst = &entry->endpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
    }

    {
        const AtrTrailPoint *second;
        AtrTrailVector *result = &entry->delta;
        const AtrTrailPoint *first = entry;
        second = entry->older;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(result)
        }
    }
    ADVANCE_TRAIL(cmd, entry);

    if (cmd->count > 3) {
        AtrTrailPoint *previous, *newest, *middle, *oldest;
        s32 num_far, num_middle, num_near;
        memset_001258f8(&scratch.curve, 0, sizeof(scratch.curve));
        distance_newest = distance_between_xyz_points(entry->endpoint.f, entry->older->endpoint.f);
        previous = entry->older;
        distance_middle = distance_between_xyz_points(previous->endpoint.f, previous->older->endpoint.f);
        previous = entry->older->older;
        distance_oldest = distance_between_xyz_points(previous->endpoint.f, previous->older->endpoint.f);
        if (cmd->count == 4) {
            scratch.curve.knots.word[0] = 0;
            scratch.curve.knots.word[1] = 0x3f800000u;
            scratch.curve.knots.word[2] = 0x40000000u;
            scratch.curve.knots.word[3] = 0x40400000u;
        } else {
            scratch.curve.knots.word[1] = 0x3f800000u;
            scratch.curve.knots.word[0] = 0;
            scratch.curve.knots.word[2] = 0x40000000u;
            scratch.curve.knots.word[3] = 0x40c00000u;
        }
        i = 3;
        goto test_knots;
    read_knot:
        scratch.curve.component[0][(u32)i] = entry->position.f[0];
        scratch.curve.component[1][(u32)i] = entry->position.f[1];
        scratch.curve.component[2][(u32)i] = entry->position.f[2];
        scratch.curve.component[3][(u32)i] = entry->endpoint.f[0];
        scratch.curve.component[4][(u32)i] = entry->endpoint.f[1];
        scratch.curve.component[5][(u32)i] = entry->endpoint.f[2];
        entry = entry->older;
        --i;
    test_knots:
        if (i >= 0)
            goto read_knot;

        if (cmd->count == 4) {
            num_far = sample_dual_keyframe_curve_points(distance_oldest, 0.0f, 1.0f, scratch.far, scratch.far_end, &scratch.curve);
            {
                f32 middle_knot = 1.0f;
                num_middle = sample_dual_keyframe_curve_points(distance_middle, middle_knot, middle_knot,
                                                               scratch.middle, scratch.middle_end, &scratch.curve);
            }
            num_near = sample_dual_keyframe_curve_points(distance_newest, 2.0f, 1.0f, scratch.near, scratch.near_end, &scratch.curve);
        } else {
            num_far = sample_dual_keyframe_curve_points(distance_oldest, 0.0f, 1.0f, scratch.far, scratch.far_end, &scratch.curve);
            {
                f32 middle_knot = 1.0f;
                num_middle = sample_dual_keyframe_curve_points(distance_middle, middle_knot, middle_knot,
                                                               scratch.middle, scratch.middle_end, &scratch.curve);
            }
            num_near = sample_dual_keyframe_curve_points(distance_newest, 2.0f, 4.0f, scratch.near, scratch.near_end, &scratch.curve);
        }

        newest = tail->older;
        middle = newest->older;
        oldest = middle->older;
        i = 0;
        goto test_far;
    insert_far:
        entry = &slot->point[(s32)cmd->cursor];
        RECYCLE_TRAIL_HEAD(entry, head);
        INSERT_TRAIL_POINT(entry, oldest);
        {
            const AtrTrailVector *src = &scratch.far[(u32)i];
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            const AtrTrailVector *src = &scratch.far_end[(u32)i];
            AtrTrailVector *dst = &entry->endpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        ADVANCE_TRAIL(cmd, entry);
        ++i;
    test_far:
        if (i < num_far)
            goto insert_far;

        i = 0;
        goto test_middle;
    insert_middle:
        entry = &slot->point[(s32)cmd->cursor];
        RECYCLE_TRAIL_HEAD(entry, head);
        INSERT_TRAIL_POINT(entry, middle);
        {
            const AtrTrailVector *src = &scratch.middle[(u32)i];
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            const AtrTrailVector *src = &scratch.middle_end[(u32)i];
            AtrTrailVector *dst = &entry->endpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        ADVANCE_TRAIL(cmd, entry);
        ++i;
    test_middle:
        if (i < num_middle)
            goto insert_middle;

        i = 0;
        goto test_near;
    insert_near:
        entry = &slot->point[(s32)cmd->cursor];
        RECYCLE_TRAIL_HEAD(entry, head);
        INSERT_TRAIL_POINT(entry, newest);
        {
            const AtrTrailVector *src = &scratch.near[(u32)i];
            AtrTrailVector *dst = &entry->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            const AtrTrailVector *src = &scratch.near_end[(u32)i];
            AtrTrailVector *dst = &entry->endpoint;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        ADVANCE_TRAIL(cmd, entry);
        ++i;
    test_near:
        if (i < num_near)
            goto insert_near;
    }

    if (D_00470570)
        step = D_00470570->frame_step;
    else if (D_004703F4 != 3)
        step = 1.0f;
    else
        step = 1.2f;
    cmd->lifetime -= step;
    if (cmd->lifetime < 0.0f) {
        cmd->lifetime = 0.0f;
        cmd->flags |= 0x8000;
    }
    return 0;
}
