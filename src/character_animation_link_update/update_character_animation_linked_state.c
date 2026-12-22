#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x44];
    f32 f44;
    u8 pad1[0xB2C];
    u8 * fB74;
    u8 pad2[0x10];
    u8 * fB88;
    const s16 *fB8C;
    u8 pad3[0x24];
    u8 * fBB4;
    u8 pad4[0xE4];
    f32 fC9C;
    u8 pad5[0xC];
    s16 fCAC;
    u8 pad6[0x6A6];
    u8 * f1354;
    u8 pad7[0x44C];
    s32 f17A4;
    u8 pad8[0x14];
    s32 f17BC;
    u8 pad9[0x58];
    f32 f1818;
    s16 f181C;
    u8 pad10[0x26];
    f32 f1844;
    u8 pad11[0x216];
    s8 f1A5E;
    s8 f1A5F;
    s32 f1A60;
    s8 f1A64;
    u8 pad12[0x1];
    s16 f1A66;
    f32 f1A68;
    u8 * f1A6C;
    u8 pad13[0x588];
    s8 f1FF8;
    s8 f1FF9;
} S0;  /* arg0 */
typedef struct S1 {
    u8 pad0[0x88F0];
    f32 f88F0;
    u8 pad1[0x4];
    s32 f88F8;
    u8 pad2[0x48];
    s16 f8944;
} S1;  /* D_00470570 */
typedef struct S2 {
    u8 pad0[0x1A5E];
    s8 f1A5E;
    u8 pad1[0x599];
    s8 f1FF8;
} S2;  /* temp_a1 */
typedef struct S3 {
    u8 pad0[0x654];
    f32 f654;
    u8 pad1[0x53C];
    f32 * fB94;
} S3;  /* temp_v0 */
typedef struct S4 {
    u8 pad0[0x1818];
    f32 f1818;
    s16 f181C;
} S4;  /* temp_v1 */
typedef struct S5 {
    u8 pad0[0x14];
    s32 f14;
} S5;  /* ((S0 *) (arg0))->f1A6C */
typedef struct S6 {
    u8 pad0[0x408];
    s32 f408;
} S6;  /* ((S0 *) (arg0))->fB88 */
typedef struct S7 {
    u8 pad0[0x17A4];
    s32 f17A4;
} S7;  /* ((S0 *) (arg0))->f1354 */
typedef struct S8 {
    u8 pad0[0x10];
    s32 f10;
} S8;  /* ((S0 *) (arg0))->fB74 */
typedef struct S9 {
    u8 pad0[0xC];
    f32 fC;
} S9;  /* ((S0 *) (arg0))->fBB4 */
typedef struct S10 {
    u8 pad0[0x8];
    s32 f8;
    u8 padding[4];
} S10;  /* ((((S0 *) (arg0))->f1A66 * 0x10) + ((S5 *) (((S0 *) (arg0))- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4A;
extern void FUN_0012e100(f32 time, Vec4A *output, void *resource, s16 selector);

extern f32 distance_between_xyz_points(f32 *, f32 *);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(const void *replacement_context);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern M2C_UNK D_003F0800[];
extern S1 *D_00470570;

static inline f32 planar_limit(f32 value) {
    if (!(0.0f <= value)) return 0.0f;
    return value;
}

static inline f32 orient_planar_limit(f32 height, f32 limit) {
    if (!(height <= 0.0f)) return -limit;
    return limit;
}

void update_character_animation_linked_state(S0 *arg0) {
    Vec4A sp90;
    Vec4A sp50[4];
    Vec4A sp40;
    Vec4A sp30;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f21;
    f32 temp_f20;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f3;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s32 temp_a0;
    S2 *temp_a1;
    S3 *temp_v0;
    S4 *temp_v1;
    u8 *var_a0;

    S1 *context = D_00470570;

    if (arg0->f1A5E >= 0) {
        if (arg0->f1A64 != 0) {
            {
                S5 *resource = (S5 *)arg0->f1A6C;
                s16 selector = arg0->f1A66;
                const S10 *tracks = (const S10 *)resource->f14;
                f32 track_length = (f32)tracks[selector].f8;
                if (!(arg0->f1A68 < track_length)) {
                    arg0->f1A68 = track_length - 1.0f;
                }
            }
            {
                s16 selector = arg0->f1A66;
                void *resource = arg0->f1A6C;
                f32 time = arg0->f1A68;
                FUN_0012e100(time, sp50, resource, selector);
            }
            push_vu_register_state((const void *)(((S6 *)arg0->fB88)->f408 + ((s32)arg0->fB8C[arg0->f1A5E] * 0x40)));
            {
                Vec4A *out = &sp90;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf31, 0(out)
                }
            }
            {
                const u8 *vu_ptr1 = (const u8 *)D_003F0800;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf28, 0(vu_ptr1)
                    lqc2 vf29, 0x10(vu_ptr1)
                    lqc2 vf30, 0x20(vu_ptr1)
                    lqc2 vf31, 0x30(vu_ptr1)
                }
            }
            {
                Vec4A *out = &sp90;
                const Vec4A *in = &sp90;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddz.xyz vf1, vf30, vf1z
                    sqc2 vf1, 0(out)
                }
            }
            pop_vu_register_states(1);
            {  /* VU0 macro code */
                u8 *vu_ptr1 = (u8 *)(((u8 *) arg0) + 0x40);
                u8 *vu_ptr0 = (u8 *)(&sp50[0].x);
                asm {
                    lqc2 vf1, 0(vu_ptr0)
                    sqc2 vf1, 0(vu_ptr1)
                }
            }
            var_a0 = ((u8 *) arg0) + 0x40;
            {  /* VU0 macro code */
                u8 *vu_ptr0 = (u8 *)(&sp90.x);
                asm {
                lqc2 vf1, 0(var_a0)
                    lqc2 vf2, 0(vu_ptr0)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(var_a0)
                }
            }
        } else {
            arg0->f17A4 = (s32) (((u32)((S7 *)arg0->f1354)->f17A4 + (u32)arg0->f1A60) & 0xFFFFu);
            push_vu_register_state((const void *)(((S6 *)arg0->fB88)->f408 + ((s32)arg0->fB8C[arg0->f1A5E] * 0x40)));
            {
                Vec4A *out = &sp90;
                /* VU0 macro code */
                asm volatile {
                    sqc2 vf31, 0(out)
                }
            }
            {
                const u8 *vu_ptr1 = (const u8 *)D_003F0800;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf28, 0(vu_ptr1)
                    lqc2 vf29, 0x10(vu_ptr1)
                    lqc2 vf30, 0x20(vu_ptr1)
                    lqc2 vf31, 0x30(vu_ptr1)
                }
            }
            rotate_loaded_vu_matrix_pair_about_y(((S7 *) (arg0->f1354))->f17A4);
            {
                Vec4A *out = &sp90;
                const Vec4A *in = &sp90;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddz.xyz vf1, vf30, vf1z
                    sqc2 vf1, 0(out)
                }
            }
            pop_vu_register_states(1);
            {  /* VU0 macro code */
                u8 *vu_ptr0 = (u8 *)(arg0->f1354 + ((s32)arg0->f1A5F * 0x10) + 0x650);
                u8 *vu_ptr1 = (u8 *)(((u8 *) arg0) + 0x40);
                asm {
                    lqc2 vf1, 0(vu_ptr0)
                    sqc2 vf1, 0(vu_ptr1)
                }
            }
            var_a0 = ((u8 *) arg0) + 0x40;
            {  /* VU0 macro code */
                u8 *vu_ptr0 = (u8 *)(&sp90.x);
                asm {
                lqc2 vf1, 0(var_a0)
                    lqc2 vf2, 0(vu_ptr0)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(var_a0)
                }
            }
        }
        arg0->f17BC = 0;
        return;
    }
    if (context->f8944 == 0) {
        temp_a0 = context->f88F8;
        if ((temp_a0 == 4) || (temp_a0 == 3) || (temp_a0 == 5)) {
            temp_a0_2 = arg0->fCAC;
            if ((temp_a0_2 == 0x1B) || (temp_a0_2 == 0x1D)) {
                return;
            }
            temp_f21 = context->f88F0 * arg0->fC9C;
            if (!(((S8 *) (arg0->fB74))->f10 & 0x40) && (arg0->f1FF9 != 0)) {
                temp_a1 = (S2 *) (arg0->f1354);
                if ((temp_a1->f1A5E < 0) && (arg0->f1FF8 != -1) && (temp_a1->f1FF8 != -1)) {
                    {
                        Vec4A *dst = &sp40;
                        const u8 *src = (const u8 *)arg0 + 0x60;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(src)
                            sqc2 vf1, 0(dst)
                        }
                    }
                    {
                        Vec4A *dst = &sp30;
                        const u8 *src = arg0->f1354 + 0x60;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(src)
                            sqc2 vf1, 0(dst)
                        }
                    }
                    if (!*(const s8 *)((const u8 *)arg0 + 0x1FF9)) {
                        temp_v0 = (S3 *) (arg0->f1354);
                        sp30.y = temp_v0->f654 + *temp_v0->fB94;
                    }
                    var_f3 = sp40.y - arg0->f1844;
                    if (arg0->f181C != 0) {
                        sp40.y = arg0->f1818;
                    }
                    temp_v1 = (S4 *) (arg0->f1354);
                    if (temp_v1->f181C != 0) {
                        sp30.y = temp_v1->f1818;
                    }
                    if (!(var_f3 <= 125.0f)) {
                        temp_f1_2 = 0.1f * (var_f3 - 125.0f) * temp_f21;
                        arg0->f44 = (f32) (arg0->f44 - temp_f1_2);
                        var_f3 -= temp_f1_2;
                        sp40.y -= temp_f1_2;
                    }
                    if ((var_f3 < 33.333336f) || !(var_f3 <= 91.66667f)) {
                        temp_f1_4 = 0.03f * temp_f21;
                        arg0->f44 -= temp_f1_4;
                        sp40.y -= temp_f1_4;
                    } else if (var_f3 < 50.0f) {
                        temp_f1_3 = 0.03f * temp_f21;
                        arg0->f44 += temp_f1_3;
                        sp40.y += temp_f1_3;
                    }
                    temp_f20 = sp30.y - sp40.y;
                    {
                        Vec4A *dst = &sp40;
                        const u8 *src = (const u8 *)arg0 + 0x650;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(src)
                            sqc2 vf1, 0(dst)
                        }
                    }
                    {
                        Vec4A *dst = &sp30;
                        const u8 *src = arg0->f1354 + 0x650;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1, 0(src)
                            sqc2 vf1, 0(dst)
                        }
                    }
                    sp40.y = sp30.y = 0.0f;
                    var_f1 = (0.75f * distance_between_xyz_points(&sp40.x, &sp30.x)) - 8.0f;
                    var_f1 = planar_limit(var_f1);
                    var_f0 = temp_f20 < 0.0f ? -temp_f20 : temp_f20;
                    if (!(var_f0 <= var_f1)) {
                        var_f1 = orient_planar_limit(temp_f20, var_f1);
                        temp_f20 += var_f1;
                        arg0->f44 += 0.2f * temp_f20 * temp_f21;
                    }
                    temp_a0_3 = arg0->fCAC;
                    if ((temp_a0_3 != 0x10) && (temp_a0_3 != 0x14) && (temp_a0_3 != 0x16)) {
                        f32 current_y = arg0->f44;
                        temp_f1 = arg0->f1844;
                        temp_f3 = current_y - temp_f1;
                        temp_f0 = 0.9f * ((S9 *)(arg0->fBB4))->fC;
                        if (temp_f3 < temp_f0) {
                            arg0->f44 = (f32) (temp_f1 + temp_f0);
                        }
                    }
                }
            }
        }
    }
}
