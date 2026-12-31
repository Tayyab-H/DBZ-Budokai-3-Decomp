#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x88F8];
    s32 f88F8;
} S0;  /* D_00470570 */
typedef struct S1 {
    u8 pad0[0x40];
    u8 * f40;
    u8 pad1[0x8];
    s8 f4C;
    s8 f4D;
    u8 pad2[0x1];
    s8 f4F;
} S1;  /* temp_v0 */
typedef struct S2 {
    u8 pad0[0x1354];
    s32 f1354;
    u8 pad1[0x44C];
    s32 f17A4;
} S2;  /* arg0 */
typedef struct S3 {
    u8 pad0[0x44];
    f32 f44;
    s16 f48;
    u8 pad1[0x3];
    s8 f4D;
} S3;  /* temp_a3 */
typedef struct S4 {
    u8 pad0[0x44];
    f32 f44;
} S4;  /* ((var_v1 * 0x50) + temp_v0_2) */
typedef struct S5 {
    u8 pad0[0x30];
    u8 * f30;
} S5;  /* ((S1 *) (temp_v0))->f40 */
typedef struct S6 {
    u8 pad0[0x4C];
    s8 f4C;
    s8 f4D;
    u8 pad4E[2];
} S6;  /* ((((S1 *) (temp_v0))->f4C * 0x50) + temp_v0_2) */

extern void FUN_0021afe0(s32, void *);
extern u8 *allocate_character_shot_control_slot(u8 *);
extern f32 normalize_xyz_copy_and_return_length(void *, void *);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(void *);
typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern const char D_00469500[];
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern M2C_UNK D_003F0800[];
extern s128 D_0044A1D0[];
extern S0 *D_00470570;
extern void update_character_shot_control_task(tcb_record *);

void start_character_shot_control_task(S2 *arg0, s32 arg1, s32 arg2, s32 arg3, const void *position_override, const void *direction_override) {
    struct {
        s128 sp70;
        union { struct { u8 *shot; void *vector; u8 *character; void *slot; u8 tail[16]; } fields; s128 alignment[2]; } payload;
        s128 spA0;
    } frame;
    s32 temp_a0;
    const void *temp_s2;
    const void *temp_s1;
    
    s64 temp_v1;
    s8 temp_a0_2;
    s8 temp_a2;
    s8 temp_a2_2;
    s32 var_v1;
    S3 *temp_v0_2;
    s32 var_t0;
    u8 *temp_a0_3;
    S1 *temp_v0;

    temp_s2 = position_override;
    temp_a0 = D_00470570->f88F8;
    temp_s1 = direction_override;
    if ((temp_a0 == 4) || (temp_a0 == 5) || (temp_a0 == 8)) {
        if (arg1 > 0) {
            temp_v0 = (S1 *) (allocate_character_shot_control_slot((u8 *)arg0));
            if (temp_v0 != NULL) {
                temp_v0->f40 = (u8 *)register_tcb(&update_character_shot_control_task, 0, 0x5380, 0x20, 0x40000020, D_00469500);
                ((S5 *) (temp_v0->f40))->f30 = temp_v0;
                if (arg3 < 0) {
                    temp_v0->f4F = (s8) -(arg3 + 1);
                }
                if (temp_s2 == 0) {
                    u8 *vu_ptr0 = ((u8 *)arg0) + 0x730;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(vu_ptr0)
                        sqc2 vf1, 0(temp_v0)
                    }
                } else {
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(temp_s2)
                        sqc2 vf1, 0(temp_v0)
                    }
                }
                if (temp_s1 == 0) {
                    { s128 *destination = &frame.spA0; s128 *source = D_0044A1D0; *destination = *source; }
                    push_vu_register_state(&(*D_003F0800));
                    rotate_loaded_vu_matrix_pair_about_y(arg0->f17A4);
                    {  /* VU0 macro code */
                        u8 *vu_ptr1 = (u8 *)(((u8 *) temp_v0) + 0x10);
                        u8 *vu_ptr0 = (u8 *)(&frame.spA0);
                        asm {
                            lqc2 vf1, 0(vu_ptr0)
                            vmulax.xyzw acc, vf28, vf1x
                            vmadday.xyzw acc, vf29, vf1y
                            vmaddz.xyz vf1, vf30, vf1z
                            sqc2 vf1, 0(vu_ptr1)
                        }
                    }
                    pop_vu_register_states(1);
                } else {
                    {  /* VU0 macro code */
                        u8 *vu_ptr0 = (u8 *)(((u8 *) temp_v0) + 0x10);
                        asm {
                        lqc2 vf1, 0(temp_s1)
                            sqc2 vf1, 0(vu_ptr0)
                        }
                    }
                }
                normalize_xyz_copy_and_return_length(((u8 *) temp_v0) + 0x30, ((u8 *) temp_v0) + 0x10);
                temp_v0->f4D = (s8)arg2;
                {  /* VU0 macro code */
                    u8 *vu_ptr0 = (u8 *)(arg0->f1354 + 0x660);
                    u8 *vu_ptr1 = (u8 *)(((u8 *) temp_v0) + 0x20);
                    asm {
                        lqc2 vf1, 0(vu_ptr0)
                        sqc2 vf1, 0(vu_ptr1)
                    }
                }
                temp_v1 = (s64)temp_v0->f4D;
                if ((temp_v1 == 3) || (temp_v1 == 1)) {
                    temp_v0_2 = (S3 *)((u8 *)arg0->f1354 + 0x150);
                    var_v1 = -1;
                    var_t0 = 0;
                    temp_v0->f4D = 0;
                    temp_v0->f4C = 0;
                    goto lg0_0_test;
lg0_0_body:
                    {
                        if (temp_v0_2[var_t0].f48 > 0) {
                            temp_a0_2 = temp_v0_2[var_t0].f4D;
                            if ((temp_a0_2 != 2) && (temp_a0_2 != 1)) {
                                if (var_v1 >= 0) {
                                    if (temp_v0_2[var_v1].f44 < temp_v0_2[var_t0].f44) {
                                        goto block_25;
                                    }
                                } else {
block_25:
                                    var_v1 = var_t0;
                                }
                            }
                        }
                        var_t0 += 1;
                    }
lg0_0_test:
                    if (var_t0 < 0x10) goto lg0_0_body;
lg0_0_end:;
                    if (var_v1 >= 0) {
                        S6 *siblings = (S6 *)temp_v0_2;
                        temp_a0_3 = ((u8 *) arg0) + 0x150;
                        temp_v0->f4D = 1;
                        temp_v0->f4C = var_v1;
                        siblings[temp_v0->f4C].f4D = 1;
                        siblings[temp_v0->f4C].f4C = (s8)(((u8 *)temp_v0 - temp_a0_3) / 80);
                    }
                }
                temp_a2 = temp_v0->f4F;
                frame.payload.fields.slot = temp_v0;
                frame.payload.fields.character = ((u8 *) D_00470570) + (temp_a2 * 0x2020) + 0x830;
                FUN_0021afe0(0, &frame.payload);
                if (arg3 != 0) {
                    normalize_xyz_copy_and_return_length(&frame.sp70, ((u8 *) temp_v0) + 0x10);
                    frame.payload.fields.shot = temp_v0;
                    frame.payload.fields.vector = &frame.sp70;
                    temp_a2_2 = temp_v0->f4F;
                    frame.payload.fields.character = ((u8 *) D_00470570) + (temp_a2_2 * 0x2020) + 0x830;
                    FUN_0021afe0(5, &frame.payload);
                }
            }
        }
    }
}
