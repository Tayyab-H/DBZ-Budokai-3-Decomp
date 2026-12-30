#include "m2c_prelude.h"

extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern s32 collect_collision_segment_surface_hits(f32 *, f32 *);
extern f32 squared_distance_between_xyz_points(const f32 *, const f32 *);
extern f32 sinf_0011f4c0(f32);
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

void FUN_001a5b40(void)
{
    u8 *base = D_00470570;
    u8 *state = base + 0xA0;
    u8 *camera = state + 0xB0;
    u8 *config = state + 0x160;
    Vec center;
    Vec point;
    Vec near;
    Vec far;
    f32 angle;
    f32 t;

    angle = 0.7853982f;
    if (angle < 0.08726647f)
        angle = 0.08726647f;
    if (!(angle <= 3.0543263f))
        angle = 3.0543263f;
    *(f32 *)(camera + 0x34) = angle;

    copy_vec((u8 *)&center, ((u8 **)(base + 0x8934))[*(s32 *)(config + 0x28)] + 0x680);
    switch (*(s32 *)(config + 0x28)) {
    case 0:
    case 1:
        push_vu_register_state(D_003F0800);
        rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(((u8 **)(base + 0x8934))[*(s32 *)(config + 0x28)] + 0x17A4));
        transform_vec((u8 *)&near, config + 0x10);
        transform_vec((u8 *)&far, config);
        pop_vu_register_states(1);
        break;
    case 2:
    case 3:
        copy_vec((u8 *)&near, config + 0x10);
        copy_vec((u8 *)&far, config);
        break;
    }

    {
        f32 elapsed = *(f32 *)(state + 0x13C) < *(f32 *)(config + 0x40) ? *(f32 *)(state + 0x13C) : *(f32 *)(config + 0x40);
        t = sinf_0011f4c0(1.5707964f * elapsed / *(f32 *)(config + 0x40));
    }
    lerp_vec((u8 *)&point, (u8 *)&near, (u8 *)&far, t);
    {
        u8 *p = (u8 *)&point;
        u8 *c = (u8 *)&center;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(p)
            lqc2 vf2, 0(c)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(p)
        }
    }
    snap_to_nearby_hit(&point, &center, &point);

    if (*(f32 *)(state + 0x13C) <= 0.0f)
        t = 1.0f;
    else
        t = 0.025f * (*(f32 *)(state + 0x130) * *(f32 *)(base + 0x88F0));
    lerp_vec((u8 *)&center, camera + 0x10, (u8 *)&center, t);
    lerp_vec((u8 *)&point, camera, (u8 *)&point, t);
    copy_vec(camera + 0x10, (u8 *)&center);
    *(s32 *)(camera + 0x38) |= 1;
    copy_vec(camera, (u8 *)&point);
    *(s32 *)(camera + 0x38) |= 1;
}
