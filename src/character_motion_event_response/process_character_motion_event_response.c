#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x8AAD];
    s8 f8AAD;
    u8 pad1[0xB];
    s8 f8AB9;
} S0;  /* D_00470570 */
typedef struct S1 {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x4];
    s32 f2C;
    s16 f30;
    u8 pad2[0x4];
    s16 f36;
    s32 f38;
} S1;  /* arg1 */
typedef struct S2 {
    u8 pad0[0xCB4];
    s16 fCB4;
    s16 fCB6;
    u8 pad1[0x69C];
    s32 f1354;
    u8 pad2[0x4C];
    s16 f13A4;
    u8 pad3[0x46A];
    s32 f1810;
    s32 f1814;
    u8 pad4[0x6];
    s16 f181E;
    u8 pad5[0x8];
    s32 f1828;
    u8 pad6[0x10];
    s8 f183C;
    u8 pad7[0x7BE];
    s8 f1FFB;
    u8 pad8[0x8];
    s8 f2004;
    u8 pad9[0x1];
    s8 f2006;
} S2;  /* arg0 */

M2C_UNK FUN_001c0130();
M2C_UNK FUN_001d8fe0();
s32 FUN_001da930();
extern void FUN_001dd680(void *character_state, s32 completion_mode);
extern void FUN_001e9b00(s32 mode, s32 command, u32 selection_mask, void *output_record, float offset, float scale);
extern u32 apply_character_animation_distance_delta(float amount, void *character_state, u32 flags);
M2C_UNK apply_character_animation_mode_three_adjustment();
extern s32 apply_character_animation_value_delta(f32, void *, u32);
M2C_UNK cancel_character_animation_transition();
extern void dispatch_character_action_callback(s32, void *);
extern void dispatch_character_animation_action(void *character_state, s32 action_id);
f32 get_fixed_character_motion_duration(void *);
f32 measure_maximum_context_planar_distance();
s32 passes_character_animation_descriptor_gate();
extern s32 query_character_animation_mode_gate(void *character_state, s32 selector_mode);
extern void record_character_animation_status_event(s32, void *);
extern void release_character_animation_rpc_state_if_active(u8 *);
extern void reset_character_animation_request_state(void *);
extern void reset_character_meta_control_state(void *);
M2C_UNK stop_character_timed_flag_state();
s32 try_begin_character_motion_response();
extern void (*D_00468460[52])(void *);
extern M2C_UNK (*D_004684DC)(u8 *);
extern M2C_UNK (*D_004684E0)(u8 *);
extern M2C_UNK (*D_004684FC)(u8 *);
extern S0 *D_00470570;

s32 process_character_motion_event_response(S2 *arg0,S1 *arg1, s32 arg2) {
    M2C_UNK var_a1;
    M2C_UNK var_a1_2;
    M2C_UNK var_a3;
    M2C_UNK var_s0_2;
    s32 var_s2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_v0;

    S0 *context = D_00470570;

    var_s2 = 0;
    context->f8AAD = 0;
    if (context->f8AB9 != 0) {
        dispatch_character_action_callback(3, 0);
        var_s2 = 1;
    }
    {
        u8 *vu_ptr2 = (u8 *)(((u8 *) arg0) + 0x130);
        u8 *vu_ptr0 = (u8 *)(((u8 *) arg0) + (arg2 * 0x10) + 0x650);
        f32 midpoint = 0.5f;
        u32 midpoint_bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vu_ptr0)
            lqc2 vf2, 0(arg1)
            mfc1 midpoint_bits, midpoint
            qmtc2 midpoint_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz acc, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(vu_ptr2)
        }
    }
    {
        u8 *vu_ptr4 = (u8 *)(((u8 *) arg0) + 0xE0);
        u8 *vu_ptr3 = (u8 *)(((u8 *) arg1) + 0x10);
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(arg1)
            lqc2 vf2, 0(vu_ptr3)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(vu_ptr4)
        }
    }
    if ((var_s2 == 0) && !(arg1->f38 & 0x10) && (try_begin_character_motion_response(arg0, 0, 0) != 0)) {
        if (arg0->f13A4 > -1) {
            var_v0 = passes_character_animation_descriptor_gate(arg0);
        } else {
            var_v0 = query_character_animation_mode_gate(arg0, arg1->f24 == 1 ? 1 : 2);
        }
        if (var_v0 != 0) {
            apply_character_animation_distance_delta(get_fixed_character_motion_duration(arg0), arg0, 8);
            apply_character_animation_value_delta(100.0f, arg0, 0);
            arg0->fCB4 = 0;
            arg0->f2004 = 1;
            arg0->f1FFB = 1;
            arg0->fCB6 = 0;
            arg0->f2006 = 0;
            D_00468460[39](arg0);
            record_character_animation_status_event(1, arg0);
            return 1;
        }
        goto block_14;
    }
block_14:
    temp_v0 = M2C_FIELD(arg1, s32 (**)(s32, M2C_UNK, M2C_UNK), 0x28)(arg1->f2C, 0, 0);
    switch (temp_v0) {                              /* switch 1; irregular */
    case 2:                                         /* switch 1 */
        if (arg0->f2004 != 0) {
            reset_character_meta_control_state(0);
            var_s0 = FUN_001da930(arg0, arg1->f30, arg1->f36, var_s2 != 0 ? 0 : 1);
            if (var_s0 != -1) {
                reset_character_animation_request_state(arg0);
                cancel_character_animation_transition(arg0);
                stop_character_timed_flag_state(arg0->f1354);
                release_character_animation_rpc_state_if_active(arg0);
                FUN_001d8fe0(arg0, 0);
                if ((var_s0 == 0x14) && !(measure_maximum_context_planar_distance(0) <= 75.0f)) {
                    arg0->f181E = 0;
                    arg0->f1814 = 0x3E828F5D;
                    arg0->f1810 = 0x3FCCCCCD;
                    var_s0 = 0x10;
                    arg0->fCB4 = 0;
                }
                if ((var_s0 != 1) && (var_s0 != 0x1A)) {
                    apply_character_animation_mode_three_adjustment(arg0);
                }
                var_a1_2 = 1;
                switch (var_s0) {                   /* switch 2; irregular */
                case 20:                            /* switch 2 */
                    arg0->f183C = 0;
                    arg0->f1828 = 0x42200000;
                    FUN_001c0130(arg0, (arg1->f38 & 0x20) != 0 ? 0 : var_a1_2);
                    var_s0_2 = 0x66;
                    break;
                case 1:                             /* switch 2 */
                case 26:                            /* switch 2 */
                    arg0->f2004 = 1;
                    arg0->f1FFB = 1;
                    if (var_s0 != 0xF) {
                        arg0->fCB6 = 0;
                    }
                    arg0->f2006 = 0;
                    D_00468460[var_s0](arg0);
                    record_character_animation_status_event(1, arg0);
                    FUN_001dd680(arg0, 0);
                    var_s0_2 = 0x190;
                    break;
                default:                            /* switch 2 */
                    arg0->f2004 = 1;
                    arg0->f1FFB = 1;
                    if (var_s0 != 0xF) {
                        arg0->fCB6 = 0;
                    }
                    arg0->f2006 = 0;
                    D_00468460[var_s0](arg0);
                    record_character_animation_status_event(1, arg0);
                    var_s0_2 = 0x6B;
                    break;
                }
                if (var_s2 != 0) {
                    FUN_001e9b00(1, 0x25, 0, 0, 0, 1.0f);
                }
                dispatch_character_animation_action(arg0, var_s0_2);
            }
        }
        break;
    case 3:                                         /* switch 1 */
        arg0->f2004 = 1;
        arg0->f1FFB = 1;
        arg0->fCB6 = 0;
        arg0->f2006 = 0;
        D_00468460[31](arg0);
        record_character_animation_status_event(1, arg0);
        break;
    case 4:
        break;
    case 5:                                         /* switch 1 */
        arg0->f2004 = 1;
        arg0->f1FFB = 1;
        arg0->fCB6 = 0;
        arg0->f2006 = 0;
        D_00468460[32](arg0);
        record_character_animation_status_event(1, arg0);
        break;
    case 6:
        break;
    }
    if (temp_v0 != 0) {
        arg1->f38 = (s32) (arg1->f38 | 2);
    }
    return 0;
}
