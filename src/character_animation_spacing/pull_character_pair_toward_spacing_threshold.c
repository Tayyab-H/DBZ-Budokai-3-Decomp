#include "m2c_prelude.h"

extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
extern void apply_masked_motion_matrix_offsets(void *, u32);
extern f32 measure_maximum_context_planar_distance(s32);
extern u8 *D_00470570;

typedef union {
    u128 q;
    f32 f[4];
} Vec;

static inline void copy_vec(u8 *to, u8 *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

static inline void sync_character_motion(u8 *character)
{
    apply_masked_motion_matrix_offsets(character + 0x650, 1);
    copy_vec(character + 0x80, character + 0x650);
    *(f32 *)(character + 0x84) += **(f32 **)(character + 0xB94);
    copy_vec(character + 0x60, character + 0x650);
    if (!*(s8 *)(character + 0x1FF9))
        ((Vec *)(character + 0x60))->f[1] = ((Vec *)(character + 0x40))->f[1];
    else
        *(f32 *)(character + 0x64) = *(f32 *)(character + 0x44);
}

void pull_character_pair_toward_spacing_threshold(void)
{
    u8 *scene = D_00470570;
    s32 mode;
    f32 distance;
    struct {
        Vec delta;
        s32 rank[2];
    } work;
    s32 i;
    s32 one_sided;
    u8 *mover;
    u8 *other;

    if (*(s16 *)(scene + 0x8944) != 0)
        return;
    mode = *(s32 *)(scene + 0x88F8);
    if (mode != 3 && mode != 4)
        return;
    distance = measure_maximum_context_planar_distance(0);
    if (distance <= 150.0f)
        return;
    i = 0;
    goto test;
body:
    {
        switch (((s16 *)(scene + 0x14DC))[(u32)i * 0x1010]) {
        case 6:
        case 11:
            work.rank[(u32)i] = -1;
            break;
        case 3:
        case 12:
        case 25:
        case 26:
        case 16:
            work.rank[(u32)i] = 0;
            break;
        case 17:
        case 20:
        case 22:
        case 23:
        case 24:
            work.rank[(u32)i] = 2;
            break;
        default:
            work.rank[(u32)i] = 1;
            break;
        }
    }
    i++;
test:
    if (i < *(s32 *)(scene + 0x88D8))
        goto body;
    one_sided = 0;
    mover = scene + 0x830;
    other = scene + 0x2850;
    if (work.rank[0] > work.rank[1]) {
        mover = other;
        one_sided = 1;
        other = scene + 0x830;
    } else if (work.rank[0] < work.rank[1]) {
        one_sided = 1;
    }
    {
        u8 *out = (u8 *)&work.delta;
        u8 *a = mover + 0x650;
        u8 *b = other + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    if (one_sided) {
        u8 *target;
        u8 *step;
        distance -= 150.0f;
        scale_normalize_xyz_copy_and_return_length(distance, work.delta.f, work.delta.f);
        target = mover + 0x40;
        step = (u8 *)&work.delta;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(target)
            lqc2 vf2, 0(step)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(target)
        }
        sync_character_motion(mover);
    } else {
        u8 *target;
        u8 *step;
        distance = 0.5f * (distance - 150.0f);
        scale_normalize_xyz_copy_and_return_length(distance, work.delta.f, work.delta.f);
        target = mover + 0x40;
        step = (u8 *)&work.delta;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(target)
            lqc2 vf2, 0(step)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(target)
        }
        step = (u8 *)&work.delta;
        target = other + 0x40;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(target)
            lqc2 vf2, 0(step)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(target)
        }
        sync_character_motion(mover);
        sync_character_motion(other);
    }
}
