#include "m2c_prelude.h"
typedef struct ChainEntry ChainEntry;
struct ChainEntry {
    u8 pad0[0x40];
    ChainEntry *next;
    u8 pad1[4];
    s16 index;
    u8 pad2[6];
};

typedef struct S0 {
    u8 pad0[0x4];
    u8 * f4;
    u8 pad1[0x400];
    u32 f408;
} S0;  /* arg0 */
typedef struct S1 {
    u8 pad0[0x40];
    u8 * f40;
} S1;  /* temp_s2 */
typedef struct S2 {
    u8 pad0[0x40];
    u8 * f40;
} S2;  /* temp_s1 */
typedef struct S3 {
    u8 pad0[0x40];
    u8 * f40;
    u8 pad1[0x4];
    s16 f48;
} S3;  /* var_s1 */
typedef struct S4 {
    u8 pad0[0x40];
    u8 * f40;
    u8 pad1[0x4];
    s16 f48;
} S4;  /* var_s1 */
typedef struct S5 {
    u8 pad0[0x14];
    s32 f14;
} S5;  /* ((S0 *) (arg0))->f4 */
typedef struct S6 {
    u8 pad0[0x40];
    u8 * f40;
} S6;  /* ((S1 *) (temp_s2))->f40 */
typedef struct S7 {
    u8 pad0[0x40];
    u8 * f40;
    u8 pad1[0x4];
    s16 f48;
} S7;  /* ((S2 *) (temp_s1))->f40 */
typedef struct S8 {
    u8 pad0[0x8];
    M2C_UNK * f8;
} S8;  /* ((((S3 *) (var_s1))->f48 * 4) + arg0) */
typedef struct S9 {
    u8 pad0[0x40];
    u8 * f40;
} S9;  /* ((S3 *) (var_s1))->f40 */
typedef struct S10 {
    u8 pad0[0x8];
    M2C_UNK * f8;
} S10;  /* ((((S4 *) (var_s1))->f48 * 4) + arg0) */
typedef struct S11 {
    u8 pad0[0x48];
    s16 f48;
} S11;  /* ((S4 *) (var_s1))->f40 */
typedef struct S12 {
    u8 pad0[0x8];
    M2C_UNK * f8;
} S12;  /* ((((s64) ((s64) ((S7 *) (((S2 *) (temp_s1))->f40))->f48 << 0 */
typedef struct S13 {
    u8 pad0[0x48];
    s16 f48;
} S13;  /* ((S7 *) (((S2 *) (temp_s1))->f40))->f40 */
typedef struct S14 {
    u8 pad0[0x40];
    u8 * f40;
} S14;  /* ((S6 *) (((S1 *) (temp_s2))->f40))->f40 */
typedef struct S15 {
    u8 pad0[0x8];
    M2C_UNK * f8;
} S15;  /* ((((S11 *) (((S4 *) (var_s1))->f40))->f48 * 4) + arg0) */
typedef struct S16 {
    u8 pad0[0x8];
    M2C_UNK * f8;
} S16;  /* ((((S13 *) (((S7 *) (((S2 *) (temp_s1))->f40))->f40))->f48 * */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4A;

typedef struct {
    Vec4A basis[4];
    Vec4A orientation;
    u8 snapshot_tail[0x30];
} ChainRecord;

typedef struct {
    u8 pad0[0x14];
    ChainEntry *entries;
} ChainFactory;

typedef struct {
    u8 pad0[4];
    ChainFactory *factory;
    ChainRecord *records[256];
    u32 matrix_address;
} ChainMotion;

extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void * memcpy_00125740(void *, void *, u32);
M2C_UNK motion_quaternion_to_angle_triplet();
M2C_UNK motion_short_angles_to_quaternion();
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void select_character_transform_matrix_with_vu_save(void *, s32, f32 *);

void solve_motion_chain_point_constraint(u8 *arg0, s32 arg1, const Vec4A *arg2, s32 arg3) {
    s32 sp23C;
    s32 sp238;
    s32 sp234;
    Vec4A sp1B0[8];
    Vec4A sp130[8];
    Vec4A sp120;
    Vec4A sp110;
    Vec4A sp100;
    Vec4A spF0;
    Vec4A spE0;
    Vec4A spD0;
    Vec4A spC0;
    Vec4A spB0;
    s32 spAC;
    f32 *temp_a0;
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    ChainRecord *temp_s0;
    ChainRecord *temp_s3;
    s16 temp_a1;
    ChainEntry *temp_s2;
    s32 var_s6;
    s32 var_s3;
    s32 var_s7;
    ChainEntry *var_s1;
    s32 var_s0;

    ChainMotion *motion = (ChainMotion *)arg0;

    spAC = arg3;
    {
        const ChainFactory *factory = motion->factory;
        Vec4A *origin = &sp120;
        u32 root_offset = (u32)arg1 * sizeof(ChainEntry);
        temp_s2 = (ChainEntry *)((u8 *)factory->entries + root_offset);
        var_s1 = temp_s2->next->next;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(origin)
        }
    }
    memcpy_00125740(sp130, motion->records[var_s1->next->index], 0x80);
    memcpy_00125740(sp1B0, motion->records[var_s1->next->next->index], 0x80);
    var_s0 = 1;
    var_s6 = -1;
    var_s7 = 0;
    var_s3 = 0;
    var_s1 = var_s1->next->next;
loop_1:
    temp_a1 = var_s1->index;
    select_character_transform_matrix_with_vu_save(arg0, temp_a1, (f32 *)(motion->matrix_address + ((u32)(s32)temp_a1 * 0x40u)));
    select_character_transform_matrix_with_vu_save(arg0, arg1, (f32 *)(motion->matrix_address + ((u32)arg1 * 0x40u)));
    {
        u8 *vu_ptr1 = (u8 *)(&spF0.x);
        u8 *vu_ptr0 = (u8 *)(motion->matrix_address + ((u32)(s32)var_s1->index * 0x40u) + 0x30);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vu_ptr0)
            sqc2 vf1, 0(vu_ptr1)
        }
    }
    {
        u8 *vu_ptr3 = (u8 *)(&spE0.x);
        u8 *vu_ptr2 = (u8 *)(motion->matrix_address + ((u32)arg1 * 0x40u) + 0x30);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vu_ptr2)
            sqc2 vf1, 0(vu_ptr3)
        }
    }
    {
        u8 *vu_ptr4 = (u8 *)(&sp110.x);
        u8 *vu_ptr3 = (u8 *)(&spE0.x);
        u8 *vu_ptr1 = (u8 *)(&spF0.x);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vu_ptr3)
            lqc2 vf2, 0(vu_ptr1)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(vu_ptr4)
        }
    }
    normalize_vector3_in_place(&sp110.x);
    {
        u8 *vu_ptr1 = (u8 *)(&sp100.x);
        u8 *vu_ptr0 = (u8 *)(&spF0.x);
        /* VU0 macro code */
        asm volatile {
        lqc2 vf1, 0(arg2)
            lqc2 vf2, 0(vu_ptr0)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(vu_ptr1)
        }
    }
    normalize_vector3_in_place(&sp100.x);
    save_vu_matrix_and_load_optional((const void *)(motion->matrix_address + ((u32)(s32)var_s1->index * 0x40u)));
    invert_affine_matrix_or_current_vu_transform(0);
    {
        Vec4A *out = &sp110;
        const Vec4A *in = &sp110;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(in)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(out)
        }
    }
    {
        Vec4A *out = &sp100;
        const Vec4A *in = &sp100;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(in)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(out)
        }
    }
    {
        /* VU0 macro code */
        asm volatile {
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    build_half_angle_quaternion(&spD0.x, &sp110.x, &sp100.x);
    if ((spD0.w < 0.999998f) && !(spD0.w < 0.6f)) {
        temp_s3 = motion->records[var_s1->index];
        if (var_s0 == 1) {
            multiply_quaternion_xyzw(&sp120.x, &sp120.x, &spD0.x);
        }
        temp_a0 = &temp_s3->orientation.x;
        multiply_quaternion_xyzw(temp_a0, temp_a0, &spD0.x);
        save_vu_matrix_and_load_optional(temp_s3);
        apply_quaternion_transform_to_vu_matrix(&spD0, 0);
        /* VU0 macro code */
        asm {
            sqc2 vf28, 0(temp_s3)
            sqc2 vf29, 0x10(temp_s3)
            sqc2 vf30, 0x20(temp_s3)
            sqc2 vf31, 0x30(temp_s3)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        var_s3 = 1;
    }
    {
    ChainEntry *link;
    link = var_s1->next;
    var_s0 += 1;
    var_s1 = link->next;
    }
    if (var_s0 > 1) {
        if (var_s3 != 0) {
            var_s6 = 0;
        } else {
            var_s6 += 1;
        }
        if (var_s6 < 2) {
            var_s0 = 0;
            var_s3 = 0;
            var_s1 = temp_s2->next->next;
            goto block_13;
        }
    } else {
block_13:
        var_s7 += 1;
        if (var_s7 < 0x11) {
            goto loop_1;
        }
    }
    if (spAC == 0) {
        var_s1 = temp_s2->next->next->next;
        temp_s3 = motion->records[var_s1->index];
        temp_s0 = motion->records[var_s1->next->index];
        memcpy_00125740(temp_s3, sp130, 0x80);
        memcpy_00125740(temp_s0, sp1B0, 0x80);
        motion_quaternion_to_angle_triplet(&sp23C, &sp238, &sp234, &sp120.x);
        motion_short_angles_to_quaternion(&spC0, (s32)(0u - (u32)sp23C), 0, 0);
        motion_short_angles_to_quaternion(&spB0, 0, sp238, sp234);
        temp_a0_2 = &temp_s3->orientation.x;
        multiply_quaternion_xyzw(temp_a0_2, temp_a0_2, &spC0.x);
        temp_a0_3 = &temp_s0->orientation.x;
        multiply_quaternion_xyzw(temp_a0_3, temp_a0_3, &spB0.x);
        save_vu_matrix_and_load_optional(temp_s3);
        apply_quaternion_transform_to_vu_matrix(&spC0, 0);
        /* VU0 macro code */
        asm {
            sqc2 vf28, 0(temp_s3)
            sqc2 vf29, 0x10(temp_s3)
            sqc2 vf30, 0x20(temp_s3)
            sqc2 vf31, 0x30(temp_s3)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        save_vu_matrix_and_load_optional(temp_s0);
        apply_quaternion_transform_to_vu_matrix(&spB0, 0);
        /* VU0 macro code */
        asm {
            sqc2 vf28, 0(temp_s0)
            sqc2 vf29, 0x10(temp_s0)
            sqc2 vf30, 0x20(temp_s0)
            sqc2 vf31, 0x30(temp_s0)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
}
