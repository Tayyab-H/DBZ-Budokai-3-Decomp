#include "m2c_prelude.h"

extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern s32 collect_collision_segment_surface_hits(f32 *, f32 *);
extern f32 squared_distance_between_xyz_points(const f32 *, const f32 *);
extern u8 D_003F0800[];
extern u8 *D_0046FDC8;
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

static inline void transform_vec(u8 *to, u8 *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(to)
    }
}

static inline void lerp_vec(u8 *out, u8 *from, u8 *to, f32 t)
{
    s32 weight_bits;
    u8 *a = from;
    u8 *b = to;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 weight_bits, t
        nop
        qmtc2 weight_bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

/* Writes to result the first collision hit within 2 units of end on the segment start..end, or end itself. */
static inline void snap_to_nearby_hit(Vec *result, Vec *start, Vec *end)
{
    s32 count;
    u8 *hits;
    s32 i;

    count = collect_collision_segment_surface_hits(start->f, end->f);
    hits = D_0046FDC8;
    for (i = 0; i < count; i++) {
        if (squared_distance_between_xyz_points((f32 *)(hits + i * 0x30), end->f) < 4.0f) {
            copy_vec((u8 *)result, hits + i * 0x30);
            return;
        }
    }
    copy_vec((u8 *)result, (u8 *)end);
}

static inline void zero_vec(u8 *to)
{
    /* VU0 macro code */
    asm volatile { sqc2 vf0, 0(to) }
}
static inline void add_vec(u8 *to, u8 *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(to)
        lqc2 vf2, 0(from)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(to)
    }
}
void FUN_001a5ef0(void)
{
    u8 *scene = D_00470570;
    s32 selector = *(s32 *)(scene + 0x228);
    u8 *state;
    u8 *camera;
    u8 *config;
    u8 *actor;
    Vec sp80;
    Vec sp70;
    Vec sp60;
    f32 weight;
    f32 angle;
    actor = *(u8 **)(scene + 0x8934);
    state = scene + 0xA0;
    camera = state + 0xB0;
    config = state + 0x160;
    switch (selector) {
    case 0:
    case 1:
        copy_vec((u8 *)&sp70, ((u8 **)(scene + 0x8934))[*(s32 *)(config+0x28)] + 0x650);
        push_vu_register_state(D_003F0800);
        rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(((u8 **)(scene + 0x8934))[*(s32 *)(config+0x28)] + 0x17A4));
        transform_vec((u8 *)&sp80, config);
        pop_vu_register_states(1);
        break;
    case 2:
        zero_vec((u8 *)&sp70);
        copy_vec((u8 *)&sp80, config);
        break;
    case 3:
        {
            u8 *out;
            u8 *first;
            u8 *other = *(u8 **)(actor+0x1354);
            f32 half = 0.5f;
            u32 half_bits;
            u8 *second;
            first = actor+0x650;
            out = (u8 *)&sp70;
            second = other+0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(first)
                lqc2 vf2, 0(second)
                mfc1 half_bits, half
                qmtc2 half_bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(out)
            }
            copy_vec((u8 *)&sp80, config);
        }
        break;
    }
    { u8 *to = (u8 *)&sp70; u8 *from = (u8 *)&sp80;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(to)
            lqc2 vf2,0(from)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(to)
        }
    }
    if (*(f32 *)(state+0x13C) == 0.0f)
        weight = 1.0f;
    else
        weight = 0.15f * (*(f32 *)(state+0x130) * *(f32 *)(scene+0x88F0));
    lerp_vec((u8 *)&sp70, camera+0x10, (u8 *)&sp70, weight);
    copy_vec(camera+0x10, (u8 *)&sp70);
    *(s32 *)(camera+0x38) |= 1;
    if (*(f32 *)(state+0x13C) == 0.0f) {
        switch (*(s32 *)(config+0x2C)) {
        case 0:
        case 1:
            copy_vec((u8 *)&sp60, ((u8 **)(scene+0x8934))[*(s32 *)(config+0x2C)]+0x650);
            push_vu_register_state(D_003F0800);
            rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(((u8 **)(scene+0x8934))[*(s32 *)(config+0x2C)]+0x17A4));
            transform_vec((u8 *)&sp80, config+0x10);
            pop_vu_register_states(1);
            break;
        case 2:
            zero_vec((u8 *)&sp60);
            copy_vec((u8 *)&sp80, config+0x10);
            break;
        case 3:
            {
                /* FAITHFUL_HAZARD: stock writes sp70, leaves sp60 unset in case 3. */
                u8 *out;
                u8 *first;
                u8 *other = *(u8 **)(actor+0x1354);
                f32 half = 0.5f;
                u32 half_bits;
                u8 *second;
                first = actor+0x650;
                out = (u8 *)&sp70;
                second = other+0x650;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(first)
                    lqc2 vf2, 0(second)
                    mfc1 half_bits, half
                    qmtc2 half_bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz acc, vf1, vf0x
                    vmaddx.xyz vf1, vf2, vf3x
                    sqc2 vf1, 0(out)
                }
                copy_vec((u8 *)&sp80, config+0x10);
            }
            break;
        }
        { u8 *to = (u8 *)&sp60; u8 *from = (u8 *)&sp80;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(to)
            lqc2 vf2,0(from)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(to)
        }
    }
        snap_to_nearby_hit(&sp60, &sp70, &sp60);
        copy_vec(camera, (u8 *)&sp60);
        angle = 0.7853982f;
        *(s32 *)(camera+0x38) |= 1;
        if (angle < 0.08726647f)
            angle = 0.08726647f;
        if (!(angle <= 3.0543263f))
            angle = 3.0543263f;
        *(f32 *)(camera+0x34)=angle;
    }
}
