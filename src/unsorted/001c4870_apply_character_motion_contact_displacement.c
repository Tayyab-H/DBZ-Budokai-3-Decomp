#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 alignment;
    f32 v[4];
} Vec;
typedef struct {
    Vec center;
    f32 radius;
    f32 radius2;
} Query;
typedef struct {
    Vec point;
    Vec normal;
    s32 kind;
    u8 tail[12];
} Contact;
typedef char contact_stride[(sizeof(Contact)==48 && offsetof(Contact,kind)==32)?1:-1];
extern Contact *D_0046FDC8;
extern u8 *D_00470570;

extern s32 FUN_001ff4f0(const Query *, const f32 *, s32);
extern void set_collision_state_bit_1(void);
extern void clear_collision_dispatch_pending(void);
extern f32 distance_between_xyz_points(const f32 *, const f32 *);
extern f32 normalize_xyz_copy_and_return_length(f32 *, const f32 *);
extern f32 dot_product_xyz(const f32 *, const f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);
extern void scale_vector4(f32,f32 *,const f32 *);
extern void apply_character_animation_constraint_transform(void *,s32);

void apply_character_motion_contact_displacement(u8 *actor)
{
    Query query;
    Vec displacement, total, normal, correction, unit, own_facing, peer_facing;
    s32 count, primary, secondary;
    Contact *records;
    s32 i;
    if (*(s8 *)(actor + 0x1FFB) == 0)
        return;
    {
        Vec *dst = &query.center;
        const u8 *src = actor + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
    }
    query.radius = 8.0f;
    query.radius2 = query.radius * query.radius;
    {
        Vec *dst = &displacement;
        const u8 *src = actor + 0x650;
        const u8 *old = actor + 0x7B0;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(old)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    if (*(s8 *)(actor + 0x1FFC)) {
        set_collision_state_bit_1();
        *(s8 *)(actor + 0x1FFC) = 0;
    }
    count = FUN_001ff4f0(&query, displacement.v, 0);
    clear_collision_dispatch_pending();
    records = D_0046FDC8;
    primary = 0;
    secondary = 0;
    {
        Vec *dst = &total;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(dst)
        }
    }
    for (i = 0; i < count; ++i) {
        f32 depth;
        if (records[i].kind == 1) {
            if (primary == 0) {
                Vec *dst = &total;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf0, 0(dst)
                }
                secondary = 0;
            }
            primary++;
        } else {
            if (primary > 0)
                continue;
            secondary++;
        }
        depth = query.radius - distance_between_xyz_points(query.center.v, records[i].point.v);
        {
            Vec *dst = &normal;
            const Vec *src = &records[i].normal;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        normal.v[1] = 0.0f;
        if (primary > 1 || secondary > 1) {
            normalize_xyz_copy_and_return_length(unit.v, total.v);
            if (dot_product_xyz(normal.v, unit.v) < 0.5f) {
                if (records[i].kind == 1)
                    primary--;
                else
                    secondary--;
            }
        }
        scale_normalize_xyz_copy_and_return_length(depth, correction.v, normal.v);
        {
            Vec *dst = &total;
            const Vec *src = &correction;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(dst)
                lqc2 vf2, 0(src)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
        }
    }
    primary = primary > 0 ? primary : secondary;
    if (primary <= 0)
        return;
    scale_vector4(1.0f / (f32)primary, total.v, total.v);
    {
        u8 *dst = actor + 0x40;
        const Vec *src = &total;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    apply_character_animation_constraint_transform(actor, -1);
    if (*(s8 *)(D_00470570 + 0x8AB0) == 0) {
        f32 combined, d;
        {
            Vec *dst = &own_facing;
            const u8 *src = actor + 0x80;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        {
            Vec *dst = &peer_facing;
            const u8 *src = *(u8 **)(actor + 0x1354) + 0x80;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        own_facing.v[1] = 0.0f;
        peer_facing.v[1] = 0.0f;
        {
            const u8 *peer = *(u8 **)(actor + 0x1354);
            const u8 *own_config = *(u8 **)(actor + 0xBB4);
            const u8 *peer_config = *(const u8 **)(peer + 0xBB4);
            f32 own_radius = *(const f32 *)(own_config + 0x10);
            f32 peer_radius = *(const f32 *)(peer_config + 0x10);
            combined = 3.0f + (own_radius + peer_radius);
        }
        d = distance_between_xyz_points(own_facing.v, peer_facing.v);
        if (!(0.5f * (combined - d) <= 0.0f))
            *(s8 *)(D_00470570 + 0x8AB0) = 1;
    }
    if (*(s8 *)(D_00470570 + 0x8AB0) != 0) {
        u8 *dst = *(u8 **)(actor + 0x1354) + 0x40;
        const Vec *src = &total;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        apply_character_animation_constraint_transform(*(u8 **)(actor + 0x1354), -1);
    }
}
