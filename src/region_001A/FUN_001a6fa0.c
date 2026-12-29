#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x88EC];
    s32 f88EC;
    u8 pad1[0x44];
    u8 * f8934;
    u8 * f8938;
} S0;  /* temp_v1 */
typedef struct S1 {
    u8 pad0[0x34];
    f32 f34;
    s32 f38;
} S1;  /* temp_s2 */
typedef struct S2 {
    u8 pad0[0x1350];
    s32 f1350;
    u8 pad1[0x6E4];
    s16 f1A38;
} S2;  /* ((S0 *) (temp_v1))->f8934 */
typedef struct S3 {
    u8 pad0[0x1350];
    s32 f1350;
    u8 pad1[0x6E4];
    s16 f1A38;
} S3;  /* ((S0 *) (temp_v1))->f8938 */

extern void rotate_vu_matrix_xz_basis(f32);
typedef struct { f32 x, y, z, w; } Vec4A __attribute__((aligned(16)));

extern void save_vu_matrix_and_load_optional(const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
extern const u8 D_003F0800[];
extern u8 *D_00470570;

void FUN_001a6fa0(void) {
    struct {
        Vec4A next_look;
        Vec4A rotated_offset;
        Vec4A cross_axis;
        Vec4A actor_delta;
        Vec4A next_position;
        Vec4A midpoint;
    } frame;
    f32 temp_f20;
    f32 var_f1;
    f32 var_f21;
    s32 temp_v0;
    s32 var_v1;
    register u8 *temp_a2;
    register u8 *temp_a1;
    register S1 *temp_s2;
    register u8 *temp_s1;
    register u8 *temp_s0;
    S0 *temp_v1;
    float retained_angle;
    float retention;
    f32 input_angle;
    float target_contribution;
    f32 previous_angle;

    temp_v1 = (S0 *) (D_00470570);
    if (temp_v1->f88EC == 0) {
        temp_a2 = ((u8 *) temp_v1) + 0xA0;
        temp_s2 = (S1 *) (temp_a2 + 0xF0);
        temp_a1 = temp_a2 + 0x80;
        temp_s1 = temp_a2 + (((S2 *) (temp_v1->f8934))->f1350 * 0x10);
        temp_s0 = temp_a2 + (((S3 *) (temp_v1->f8938))->f1350 * 0x10);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(temp_s2)
            sqc2 vf1, 0(temp_a1)
        }
        {
            register u8 *look_history = temp_a2 + 0x90;
            register const u8 *previous_look = (const u8 *)temp_s2 + 0x10;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(previous_look)
                sqc2 vf1, 0(look_history)
            }
        }
        {
            f32 midpoint = 0.5f;
            register Vec4A *out = &frame.midpoint;
            s32 midpoint_bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(temp_s1)
                lqc2 vf2, 0(temp_s0)
                mfc1 midpoint_bits, midpoint
                qmtc2 midpoint_bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(out)
            }
        }
        {
            register Vec4A *out = &frame.actor_delta;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(temp_s0)
                lqc2 vf2, 0(temp_s1)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        {
            register Vec4A *out = &frame.cross_axis;
            u8 *other = (u8 *)temp_s2 + 0x10;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(other)
                lqc2 vf2, 0(temp_s2)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        frame.actor_delta.y = 0.0f;
        frame.cross_axis.y = 0.0f;
        {
            register Vec4A *cross_out = &frame.cross_axis;
            register const Vec4A *vu_ptr0 = &frame.actor_delta;
            register const Vec4A *vu_ptr1 = &frame.cross_axis;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(vu_ptr0)
                lqc2 vf2, 0(vu_ptr1)
                vopmula.xyz acc, vf1, vf2
                vopmsub.xyz vf1, vf2, vf1
                sqc2 vf1, 0(cross_out)
            }
        }
        if (!(frame.cross_axis.y <= 0.0f)) {
            var_f21 = 1.0f;
        } else {
            var_f21 = -1.0f;
        }
        frame.cross_axis.x = 0.0f;
        frame.cross_axis.y = var_f21;
        frame.cross_axis.z = 0.0f;
        frame.cross_axis.w = 1.0f;
        {
            register Vec4A *cross_out = &frame.cross_axis;
            register const Vec4A *vu_ptr0 = &frame.actor_delta;
            register const Vec4A *vu_ptr1 = &frame.cross_axis;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(vu_ptr0)
                lqc2 vf2, 0(vu_ptr1)
                vopmula.xyz acc, vf1, vf2
                vopmsub.xyz vf1, vf2, vf1
                sqc2 vf1, 0(cross_out)
            }
        }
        frame.cross_axis.y = 0.0f;
        temp_v0 = (s32)((S2 *)temp_v1->f8934)->f1A38 - (s32)((S3 *)temp_v1->f8938)->f1A38;
        if (temp_v0 < 0) {
            var_v1 = -temp_v0;
        } else {
            var_v1 = temp_v0;
        }
        var_f21 = temp_v0 > 0 ? -var_f21 : var_f21;
        temp_f20 = 0.01f * (f32) var_v1;
        save_vu_matrix_and_load_optional(D_003F0800);
        rotate_vu_matrix_xz_basis((3.1415927f * (2.0f * (65.0f * temp_f20 * var_f21))) / 360.0f);
        {
            register Vec4A *vu_ptr1 = &frame.rotated_offset;
            register const Vec4A *vu_ptr0 = &frame.cross_axis;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(vu_ptr0)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(vu_ptr1)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        scale_normalize_xyz_copy_and_return_length(30.0f + (2.0f * temp_f20), &frame.rotated_offset.x, &frame.rotated_offset.x);
        frame.rotated_offset.y += 8.0f * temp_f20;
        {
            register Vec4A *out = &frame.next_position;
            const Vec4A *middle = &frame.midpoint;
            const Vec4A *offset = &frame.rotated_offset;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(middle)
                lqc2 vf2, 0(offset)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        {
            register Vec4A *out = &frame.next_position;
            f32 position_weight = 0.08f;
            register const Vec4A *src = &frame.next_position;
            s32 position_bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(temp_s2)
                lqc2 vf2, 0(src)
                mfc1 position_bits, position_weight
                qmtc2 position_bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(out)
            }
        }
        {
            register Vec4A *out = &frame.next_look;
            f32 midpoint = 0.5f;
            s32 midpoint_bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(temp_s1)
                lqc2 vf2, 0(temp_s0)
                mfc1 midpoint_bits, midpoint
                qmtc2 midpoint_bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(out)
            }
        }
        frame.next_look.y += 1.0f;
        {
            register Vec4A *out = &frame.next_look;
            register const u8 *last = (const u8 *)temp_s2 + 0x10;
            f32 look_weight = 0.09f;
            register const Vec4A *src = &frame.next_look;
            s32 look_bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(last)
                lqc2 vf2, 0(src)
                mfc1 look_bits, look_weight
                qmtc2 look_bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(out)
            }
        }
        {
            register u8 *out = (u8 *)temp_s2 + 0x10;
            const Vec4A *src = &frame.next_look;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(out)
            }
        }
        temp_s2->f38 = (s32) (temp_s2->f38 | 1);
        {
            u8 *vu_ptr0 = (u8 *)(&frame.next_position.x);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(vu_ptr0)
                sqc2 vf1, 0(temp_s2)
            }
        }
        temp_s2->f38 = (s32) (temp_s2->f38 | 1);
        retention = 0.990f;
        previous_angle = temp_s2->f34;
        input_angle = previous_angle;
        retained_angle = retention * input_angle;
        target_contribution = 0.00959931f;
        var_f1 = retained_angle + target_contribution;
        if (var_f1 < 0.08726647f) {
            var_f1 = 0.08726647f;
        }
        if (!(var_f1 <= 3.0543263f)) {
            var_f1 = 3.0543263f;
        }
        temp_s2->f34 = var_f1;
    }
}
