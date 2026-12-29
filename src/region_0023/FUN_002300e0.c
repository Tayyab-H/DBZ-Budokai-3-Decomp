#include "m2c_prelude.h"

extern s32 FUN_001d7bc0(u8 *);
u32 advance_pseudorandom_state(s32);
s32 count_character_animation_selector_matches(void *, s32);
extern s32 evaluate_character_resource_selector(u8 *, s32);
s32 evaluate_resource_action_limits(void *, s32 *);
f32 get_fixed_character_motion_duration(void *);
extern s32 is_character_pair_motion_action_ready(u8 *);
s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 lookup_animation_hyper_mode_mask(void);
extern f32 measure_maximum_context_planar_distance(const void *);
s32 select_character_resource_action(u8 *);
extern s8 D_0044FAB0[];
extern u16 D_0044FB10[];
extern f32 D_0046FE30;
extern u8 *D_00470570;
extern u8 D_004E0660[];
extern u8 D_0058BBB0[];

typedef struct ActionOption ActionOption;
typedef struct {
    s16 option_count;
    s16 eligible_count;
    u8 unknown04[2];
    s8 runtime_slot;
    u8 alternate_mode;
    ActionOption **all_options;
    ActionOption **eligible_options;
    s16 *candidate_indices;
    s16 *candidate_flags;
} ActionRequest;

typedef struct GateNode { u8 pad0[0x10]; f32 time; s32 flags; struct GateNode *next; s32 kind; } GateNode;
typedef struct ActionRuntime { u8 pad0[0xE]; s16 subtype; u8 pad10[0x10]; s32 flags; u8 pad24[8]; u8 chance; } ActionRuntime;
typedef struct Actor {
    u8 pad_0[0xD4];
    f32 fD4;
    u8 pad_D8[0x57C];
    f32 f654;
    u8 pad_658[0x544];
    s32 fB9C;
    u8 pad_BA0[0x4];
    s32 fBA4;
    u8 pad_BA8[0x8];
    s16 * fBB0;
    u8 pad_BB4[0xA4];
    f32 fC58;
    u8 pad_C5C[0x50];
    s16 fCAC;
    u8 pad_CAE[0x6A2];
    s32 f1350;
    u8 pad_1354[0x44C];
    ActionRuntime *f17A0;
    u8 pad_17A4[0x8];
    s32 f17AC;
    u8 pad_17B0[0x10];
    f32 f17C0;
    f32 f17C4;
    u8 pad_17C8[0x8];
    f32 f17D0;
    f32 f17D4;
    u8 pad_17D8[0x70];
    f32 f1848;
    u8 pad_184C[0x1F4];
    f32 f1A40;
    u8 pad_1A44[0x9C];
    GateNode * f1AE0;
    u8 pad_1AE4[0x214];
    u8 *f1CF8;
    u8 pad_1CFC[0x2FD];
    s8 f1FF9;
} Actor;

typedef struct Tuning Tuning;
typedef struct Limits Limits;
typedef struct Row {
    u8 pad_0[0x8];
    const Tuning *f8;
    const Limits *fC;
    u8 pad_10[0x7];
    s8 f17;
    u8 pad_18[0x4];
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad_22[0xA];
    f32 f2C;
    f32 f30;
    u8 pad_34[0x1C];
    f32 f50;
    u8 pad_54[0x50];
    s8 fA4;
    u8 pad_A5[0xF];
    s8 fB4;
    u8 pad_B5[0x3];
    s8 fB8;
    u8 tail[0x7];
} Row;

struct Tuning {
    u8 pad_0[0xD8];
    u8 fD8;
    u8 pad_D9[0x13];
    u8 fEC;
    u8 fED;
    u8 fEE;
    u8 fEF;
    u16 fF0;
    u16 fF2;
    u16 fF4;
    u16 fF6;
    u16 fF8;
    u16 fFA;
    u16 fFC;
    u16 fFE;
    u16 f100;
    u8 pad_102[0x34];
    u16 f136;
};

struct Limits {
    s16 f0;
    s16 f2;
    u8 pad_4[0x4];
    s8 f8;
    s8 f9;
    s8 fA;
};

typedef struct Options {
    s32 flags;
    u16 f4;
    u16 f6;
    s16 f8;
    s16 fA;
    u8 pad_C[0x1];
    u8 fD;
    u16 fE;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad_18[0x2];
    u8 f1A;
} Options;
struct ActionOption {
    u8 pad0[4]; s16 minimum, maximum; s32 flags;
    u8 padC[4]; s16 selector; u8 pad12[0xE];
    Options tuning;
};

typedef struct World {
    u8 pad_0[0x7E2];
    s16 f7E2;
    u8 pad_7E4[0x810C];
    f32 f88F0;
} World;

static inline s32 scale_action_weight(s32 weight, u16 scale)
{
    return (s32)((u32)weight * (u32)scale) >> 8;
}


static inline s32 choose_action_weight(const u16 *slots, s32 roll)
{
    s32 index = -1;
    do {
        ++index;
        roll -= slots[(u32)index];
    } while (roll >= 0);
    return index;
}

s32 FUN_002300e0(u8 *arg0) {
    Actor *temp_s3;
    Row *temp_fp;
    const Tuning *temp_s7;
    Actor *temp_s5;
    Options *temp_s2;
    s32 var_s6;
    s32 var_s1_2;
    s32 temp_s0_2;
    World *sp1D0;
    const Row *sp1C0;
    const Limits *sp1B0;
    const Limits *sp1A0;
    ActionOption *sp190;
    s32 sp18C;
    s32 sp170;
    s32 sp160;
    s32 sp150;
    s32 sp140;
    s32 sp130;
    s32 sp120;
    s32 sp110;
    s32 sp100;
    s32 spF0;
    s32 spEC;
    s32 spD0;
    s32 spC0;
    u16 *spB0;
    u16 weights[38];
    GateNode *var_a3;
    ActionRequest *request = (ActionRequest *)arg0;
    s32 sp22C;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 height_gap;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f20;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f21_3;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    f32 var_f3_2;
    s16 *var_a1_4;
    s16 temp_a0_2;
    s32 temp_a0_6;
    s32 temp_v0;
    s16 temp_v0_10;
    s16 temp_v0_4;
    s16 temp_v0_6;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 var_a2_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_v1_2;
    s32 *var_s0_4;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_s0_3;
    s32 temp_s6;
    s32 temp_v0_13;
    s32 temp_v0_8;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a2_4;
    s32 var_a2_3;
    s32 var_a1_3;
    s32 var_v0;
    u32 temp_hi;
    u32 temp_s0;
    u32 var_v1;
    u8 temp_a0_3;
    u8 temp_v0_11;
    u8 temp_v0_12;
    u8 temp_v0_14;
    u8 temp_v1_2;
    u32 var_a2;
    s32 var_s0_3;
    ActionOption **var_a0;
    Options *temp_a1_2;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    ActionRuntime *temp_v0_5;
    ActionRuntime *temp_v0_7;
    u8 *temp_v1_5;
    u8 *temp_v1_8;
    s16 *var_a1_2;
    s32 temp_a0_4;
    ActionOption *temp_a0_5;

     sp1D0 = (World *)D_00470570;
    temp_v0_2 = (u8 *)sp1D0 + (request->runtime_slot * 0x2020);
    temp_s3 = (Actor *)(temp_v0_2 + 0x830);
    temp_s5 = (Actor *)M2C_FIELD(temp_v0_2, u8 **, 0x1B84);
    temp_a1 = temp_s5->f1350;
    temp_fp = &((Row *)D_0058BBB0)[M2C_FIELD(temp_v0_2, s32 *, 0x1B80)];
    temp_s7 = temp_fp->f8;
    sp1C0 = &((Row *)D_0058BBB0)[temp_a1];
    sp1B0 = temp_fp->fC;
    sp1A0 = sp1C0->fC;
    sp18C = is_phase_in_window_centered_at_180(temp_s5->f17AC, 180.0f);
    if (temp_fp->f1C == 5) {
        temp_f3 = temp_fp->f2C;
        if ((temp_f3 > 0.0f) || (temp_fp->f30 > 0.0f)) {
            if ((temp_f3 > 0.0f)) {
                temp_f0 = temp_fp->f2C = temp_fp->f2C - sp1D0->f88F0;
                if ((temp_f0 > 0.0f)) return -1;
                var_s0 = temp_fp->f20;
                temp_fp->f2C = 0.0f;
            }
            temp_f2 = temp_fp->f30;
            if ((temp_f2 > 0.0f)) {
                height_gap = temp_s5->f654 - temp_s3->f654;
                if (sp18C != 0) {
                    temp_f2 += (f32)sp1A0->fA / 16.0f;
                } else {
                    temp_f2 += (f32)sp1A0->f9 / 16.0f;
                }
                temp_f2 -= temp_s5->fD4 * D_0046FE30;
                if (height_gap > temp_f2) return -1;
                var_s0 = temp_fp->f20;
                temp_fp->f30 = 0.0f;
            }
            var_s0 = request->candidate_indices[var_s0];
            if (var_s0 < 0 || var_s0 >= request->eligible_count) var_s0 = -2;
            return var_s0;
        }
    }
    var_f20 = measure_maximum_context_planar_distance(0);
    temp_v0_4 = temp_s5->fCAC;
    sp170 = (s32) temp_v0_4;
    sp160 = (s32) *(&(*D_0044FAB0) + temp_v0_4);
    if (request->alternate_mode == 0) {
        temp_v1 = temp_s3->fCAC;
        if (temp_v1 != 0x1A) {
            if (temp_v1 == 0x19) {
                goto block_24;
            }
            goto block_38;
        }
block_24:
        if ((var_f20 < (f32) sp1B0->f0) && (temp_fp->f1C != 7)) {
            temp_v0_5 = temp_s5->f17A0;
            if (temp_v0_5 != NULL) {
                var_a2 = temp_v0_5->chance;
                if (var_a2 == 0) {
                    if (temp_v0_5->subtype != 0) var_a2 = 0x32;
                    else var_a2 = 0x64;
                }
                temp_v1_2 = temp_s7->fD8;
                temp_s0 = (u32)((s32)(var_a2 * (u32)temp_v1_2) / 100);
                if (evaluate_resource_action_limits(temp_s5, &sp22C) != 0) {
                    if (((u32)advance_pseudorandom_state(0x20) / 10U) % 100U < temp_s0) {
                        temp_fp->f1C = 5;
                    } else {
                        temp_fp->f1C = 7;
                    }
                    goto block_38;
                }
                return -1;
            }
        }
block_38:
        temp_v1_3 = temp_fp->f1C;
        if ((temp_v1_3 != 5) && (temp_v1_3 != 6)) {
            return -2;
        }
        goto block_58;
    }
    temp_v1_4 = request->option_count;
    var_a2_2 = 0;
    for (var_a1 = 0; var_a1 < temp_v1_4; var_a1++) {
        temp_v0_6 = request->all_options[var_a1]->minimum;
        if (var_a2_2 < temp_v0_6) {
            var_a2_2 = temp_v0_6;
        }
    }
    if ((s32)temp_s3->fC58 < var_a2_2) {
        return -1;
    }
    switch (sp160) {                                /* irregular */
    case 5:
        var_s0_3 = temp_s7->fED;
        break;
    case 6:
        var_s0_3 = temp_s7->fEE;
        break;
    default:
        var_s0_3 = temp_s7->fEC;
        break;
    }
    if (((u32)advance_pseudorandom_state(0x20) / 10U) % 100U >= var_s0_3) {
        return -2;
    }
block_58:
    if (request->alternate_mode == 0) {
        temp_v0 = select_character_resource_action(arg0);
        if (temp_v0 != -2) {
            return temp_v0;
        }
    }
    if (temp_s3->fCAC == 9) {
        var_f20 -= 20.0f;
    }
    if (sp170 == 9) {
        var_f20 -= 20.0f;
    }
    if (var_f20 < 0.0f) {
        var_f20 = 0.0f;
    }
    sp150 = 0;
    if (sp170 != 0x10) {
        if (sp18C != 0) {
            goto block_70;
        }
    } else {
block_70:
        sp150 = 1;
    }
    if (sp170 == 0xF && (temp_v0_7 = temp_s5->f17A0) != NULL) {
        var_s0_4 = &temp_v0_7->flags;
    } else {
        var_s0_4 = NULL;
    }
    sp140 = 0;
    if ((evaluate_resource_action_limits(temp_s5, NULL) == 0) && (var_s0_4 != NULL) && ((*var_s0_4 & 0x14) == 0x14)) {
        sp140 = 1;
    }
    temp_fp->fB4 = 0;
    temp_fp->fB8 = 0;
    sp130 = 0;
    sp120 = 0;
    sp110 = (s32) temp_s7->f136 >> 5;
    sp100 = 0;
    if (sp100 < request->eligible_count) {
        spC0 = 0;
        spB0 = weights;
        do {
            sp190 = *(ActionOption **)((u8 *)request->eligible_options + spC0);
            temp_s0_2 = sp190->tuning.flags;
            temp_s2 = &sp190->tuning;
            var_s6 = sp190->tuning.f4;
            var_s1_2 = 0x100;
            if (sp190->flags & 0x800) {
                temp_fp->fB4 = 1;
            }
            if (temp_s2->flags & 0x1000) {
                temp_fp->fB8 = 1;
            }
            spF0 = 0;
            spEC = 0;
            spD0 = 0;
            if (sp190->flags & 2) {
                spF0 = sp190->selector;
                spEC = evaluate_character_resource_selector((u8 *)temp_s3, spF0);
                temp_v1_5 = &(*D_004E0660) + (spF0 * 0x28);
                if (M2C_FIELD(temp_v1_5, u8 *, 0xB) & 2) {
                    spD0 = M2C_FIELD(temp_v1_5, u8 *, 0xF) * 0x64;
                }
            }
            var_a0_2 = temp_s2->fA + sp110;
            if (sp170 == 0x10) {
                var_a0_2 += sp1A0->f8;
            } else if (sp18C != 0) {
                var_a0_2 += 15.0f;
            }
            if ((var_f20 >= (f32)temp_s2->f8)) {
                if (var_f20 <= (f32)var_a0_2)
                    goto range_allowed;
            }
            if (!(temp_s0_2 & 4) || temp_s5->f1848 <= 0.0f) {
                var_s6 = 0;
                goto range_done;
            }
range_allowed:
            {
                if (sp160 == 7) {
                    if (!(temp_s0_2 & 4) || (temp_s5->f1848 <= 0.0f)) {
                        { s32 scaled = (s32)(((u32)temp_s2->f6 - 0x100u) * (u32)temp_s7->f100); var_s1_2 = (scaled >> 8) + 0x100; }
                    }
                    var_v0 = temp_fp->f17;
                    if (var_v0 > 0xF) {
                        var_v0 = 0xF;
                    }
                    temp_a0 = (s32)((u32)var_s1_2 * (u32)var_s6);
                    if (temp_a0 >= (s32)D_0044FB10[var_v0]) {
                        temp_s6 = temp_a0 >> 8;
                        if (!(temp_s2->flags & 0xA0)) {
                            var_s6 = (s32)((u32)temp_s6 * 4u);
                        } else {
                            var_s6 = temp_s6;
                            var_s6 >>= 2;
                        }
                    }
                }
                var_s1_2 = 0x100;
                if ((temp_s3->f1A40 > 0.0f)) { var_f3 = temp_s3->f17D4; } else { var_f3 = temp_s3->f17D0; }
                temp_v0_11 = temp_s2->fD;
                var_f2_2 = (f32)(u32)temp_v0_11;
                if (var_f3 < ((1000.0f * var_f2_2) / 16.0f)) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s2->fE);
                } else if (temp_s0_2 & 0x08000000) {
                    temp_a0_2 = request->option_count;
                    for (var_a2_3 = 0; var_a2_3 < temp_a0_2; var_a2_3++) {
                        if (sp100 == request->candidate_indices[var_a2_3])
                            break;
                    }
                    if (!(request->candidate_flags[var_a2_3] & 2)) {
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s2->fE);
                    }
                }
                if (sp160 == 5) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s2->f10);
                }
                if ((sp160 == 2) || (sp160 == 4)) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s2->f12);
                }
                if (sp150 != 0) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s2->f14);
                }
                if ((temp_s5->f1FF9 == 0) && (sp170 != 0x10)) {
                    temp_v1_6 = temp_s5->fB9C;
                    switch (temp_v1_6) {
                    case 1: case 2: case 6: case 9: case 0xA:
                    case 0x2A: case 0x2B: case 0x40: case 0x55: case 0x59:
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s2->f16);
                        break;
                    default: break;
                    }
                }
                if ((temp_s0_2 & 0x40) && (sp1D0->f7E2 == 2)) {
                    var_s1_2 = (s32)((u32)var_s1_2 * 3u) >> 1;
                }
                if ((temp_s0_2 & 0x80000000) && (temp_s3->f17C0 > temp_s5->f17C0)) {
                    var_s1_2 = 0;
                }
                if ((temp_s0_2 & 4) && (sp140 != 0)) {
                    var_s1_2 = 0;
                }
            }
range_done:
            if (sp170 == 0x10) {
                temp_a0_3 = temp_s2->f1A;
                var_f0 = (f32)(u32)temp_a0_3;
                if (var_f0 != 0.0f) {
                    var_f0_2 = (f32)(u32)temp_a0_3;
                    temp_f3_2 = 0.1f * var_f0_2;
                    { f32 height_gap = temp_s5->f654 - temp_s3->f654;
                    if (sp18C != 0) {
                        temp_f3_2 += (f32)sp1A0->fA / 16.0f;
                    } else {
                        temp_f3_2 += (f32)sp1A0->f9 / 16.0f;
                    }
                    temp_f3_2 -= temp_s5->fD4 * D_0046FE30;
                    if (height_gap < temp_f3_2) {
                        var_s1_2 = 0;
                    } }
                }
            }
            if ((temp_s0_2 & 2) && (request->alternate_mode == 0)) {
                if (var_f20 < (f32) sp1B0->f0) {
                    var_s6 = 0;
                } else if (var_f20 < (f32) sp1B0->f2) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fF0);
                } else if (((temp_s3->f17C0 - temp_s5->f17C0) > (0.5f * temp_s3->f17C4))) {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fF4);
                } else {
                    var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fF2);
                }
            }
            if (temp_s0_2 & 1) {
                if (is_character_pair_motion_action_ready((u8 *)temp_s5) == 0) {
                    var_s6 = 0;
                } else if (lookup_animation_hyper_mode_mask() & 0x100) {
                    var_s6 = 0;
                } else {
                    if ((var_f20 >= (f32) temp_s2->f8)) {
                        if ((var_f20 > (f32) (temp_s2->fA - 5))) {
                            goto block_194;
                        }
                    } else {
block_194:
                        var_s6 = 0;
                    }
                    if ((temp_s5->f1848 > 0.0f)) {
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fF6);
                    }
                    if (sp170 == 1) {
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fF8);
                    }
                    if (temp_fp->f1C == 6) {
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fFA);
                    }
                    if ((sp1C0->f50 >= 60.0f)) {
                        var_s1_2 = scale_action_weight(var_s1_2, temp_s7->fFC);
                    }
                    if ((temp_fp->fA4 <= 0) && (sp1C0->fA4 > 0)) {
                        var_s1_2 = (s32)((u32)var_s1_2 * 3u) >> 1;
                    }
                }
            }
            if (temp_s0_2 & 0x800) {
                if ((temp_s3->f1A40 > 0.0f)) { var_f21 = temp_s3->f17D4; } else { var_f21 = temp_s3->f17D0; }
                if ((*temp_s3->fBB0 != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0)) {
                    var_f1 = 0.0f;
                } else {
                    var_f1 = (f32) (*(const s8 *)((u8 *)temp_s3->f1CF8 + temp_s3->fBA4 * 0x14 + 0xDD) * 0x3E8);
                }
                if (var_f21 <= (0.5f * var_f1)) {
                    var_s6 = 0;
                }
                if ((temp_s3->f1A40 > 0.0f)) { var_f21_2 = temp_s3->f17D4; } else { var_f21_2 = temp_s3->f17D0; }
                if ((*temp_s3->fBB0 != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0)) {
                    var_f1_2 = 0.0f;
                } else {
                    var_f1_2 = (f32) (*(const s8 *)((u8 *)temp_s3->f1CF8 + temp_s3->fBA4 * 0x14 + 0xDD) * 0x3E8);
                }
                if ((var_f21_2 >= (1000.0f + var_f1_2))) {
                    var_s1_2 = (s32)((u32)var_s1_2 * 4u);
                }
            }
            if (temp_s0_2 & 8) {
                var_s1_2 = (s32)((u32)var_s1_2 * 0x10u);
            }
            if (temp_s0_2 & 0x20) {
                temp_v0_12 = temp_s7->fEF;
                temp_v1_7 = temp_v0_12 + 0xA;
                if (temp_v0_12 != 0) {
                    var_s1_2 = (s32)((u32)var_s1_2 * (u32)temp_v1_7) / 10;
                }
            }
            if (FUN_001d7bc0((u8 *)temp_s5) != 0) {
                if (temp_s0_2 & 0x140) {
                    var_s1_2 = (s32)((u32)var_s1_2 * 0x10u);
                } else {
                    var_s1_2 = var_s1_2 >> 2;
                }
            }
            if (temp_s0_2 & 0x700) {
                var_s1_2 = (s32)((u32)var_s1_2 * 3u) >> 1;
            }
            if (temp_s0_2 & 0x60001000) {
                var_s1_2 = (s32)((u32)var_s1_2 * 0x10u);
            } else if (spF0 != 0) {
                if (sp190->flags & 0x4000) {
                    var_s1_2 = (s32)((u32)var_s1_2 * 2u);
                } else {
                    if ((temp_s3->f1A40 > 0.0f)) { var_f21_3 = temp_s3->f17D4; } else { var_f21_3 = temp_s3->f17D0; }
                    if ((var_f21_3 - ((f32) spD0 + get_fixed_character_motion_duration(temp_s3))) < 0.0f) {
                        var_s1_2 = var_s1_2 >> 2;
                    }
                }
            }
            if (temp_s0_2 & 0x10000000) {
                var_a3 = temp_s3->f1AE0;
                if (var_a3 != NULL) {
                    var_a1_3 = var_a2_4 = 0;
                    var_f1_3 = 10000.0f;
                    do {
                        temp_a0_4 = var_a3->flags;
                        if (temp_a0_4 & 2) {
                            var_a1_3 = var_a2_4 = 0;
                            break;
                        }
                        if (!(temp_a0_4 & 1)) {
                            if (var_a3->kind == 1) ++var_a2_4;
                            else ++var_a1_3;
                            temp_f0_2 = var_a3->time;
                            if ((var_f1_3 > temp_f0_2)) var_f1_3 = temp_f0_2;
                        }
                        var_a3 = var_a3->next;
                    } while (var_a3 != NULL);
                    if ((var_a1_3 + var_a2_4) > 0) {
                        if (var_a1_3 > 0) {
                            if (spEC >= 2) {
                                goto block_267;
                            }
                            goto block_269;
                        }
block_267:
                        if (var_f1_3 < 15.0f) {
                            var_s1_2 = (s32)((u32)var_s1_2 * 0x10u);
                        } else {
                            goto block_269;
                        }
                    } else {
block_269:
                        var_s1_2 = var_s1_2 >> 2;
                    }
                }
            }
            temp_v0_13 = lookup_animation_hyper_mode_mask();
            if (temp_v0_13 & 0x1000) {
                var_s1_2 = 0x100;
                if (temp_s2->flags & 4) {
                    var_s6 = var_s1_2;
                } else {
                    var_s1_2 = 0;
                    var_s6 = 0;
                }
            }
            if (temp_v0_13 & 0x4000) {
                if (((temp_s2->flags & 0x14) == 0x14) && (var_s1_2 = 0x100, ((sp190->flags & 0x4000) == 0))) {
                    var_s6 = var_s1_2;
                } else {
                    var_s1_2 = 0;
                    var_s6 = 0;
                }
            }
            if ((temp_v0_13 & 0x100) && (temp_s2->flags & 1)) {
                var_s6 = 0;
            }
            var_a0_3 = (s32)((u32)var_s6 * (u32)var_s1_2) >> 8;
            if (var_s6 != 0) {
                var_a0_3 = ((s32)(((u32)var_a0_3 - 0x100u) * (u32)temp_s7->fFE) >> 8) + 0x100;
            }
            *spB0 = (u16) ((s32)((u32)var_a0_3 * 0x64u) >> 8);
            sp130 += *spB0;
            if (sp120 >= 0) {
                if (var_a0_3 >= 0x100)
                    sp120 = -1;
                else if (var_a0_3 != 0)
                    ++sp120;
            }
            spC0 += 4;
            ++spB0;
            ++sp100;
        } while (sp100 < request->eligible_count);
    }
    if (sp130 != 0) {
        if ((sp120 > 0) && ((sp130 / sp120) < 0x64)) {
            temp_v1_8 = (u8 *)&weights[sp100];
            *(u16 *)temp_v1_8 = (u16) (sp120 * 0xA);
            sp130 += *(u16 *)temp_v1_8;
        }
        var_v1 = ((u32)advance_pseudorandom_state(0x20) / 10U) % (u32)sp130;
        var_s1 = choose_action_weight(weights, var_v1);
        temp_fp->f2C = 0.0f;
        temp_fp->f30 = 0.0f;
        if (var_s1 == sp100) {
            var_s1 = -2;
        } else {
            temp_a0_5 = request->eligible_options[var_s1];
            temp_a1_2 = &temp_a0_5->tuning;
            if (sp170 == 0x10) {
                temp_v0_14 = temp_a1_2->f1A;
                var_f1_4 = (f32)(u32)temp_v0_14;
                temp_fp->f30 = (f32) (0.1f * var_f1_4);
                temp_fp->f1E = 2;
            } else if ((sp170 <= 0xF) || (sp170 == 0x13) || (sp170 == 0x1A) || ((s32) temp_a1_2->f4 < 0x80)) {
                temp_s0_3 = temp_a0_5->maximum - (s32)temp_s3->fC58;
                if (temp_s0_3 > 0) {
                    temp_hi = ((u32)advance_pseudorandom_state(0x20) / 10U) % (u32)temp_s0_3;
                    var_f1_5 = (f32)temp_hi;
                    temp_fp->f2C = var_f1_5;
                    if (var_f1_5 < 15.0f) {
                        temp_fp->f2C = 0.0f;
                    }
                } else {
                    temp_fp->f2C = 0.0f;
                }
            }
        }
    } else {
        temp_fp->f2C = 0.0f;
        temp_fp->f30 = 0.0f;
        var_s1 = -2;
    }
    if ((var_s1 != -2) && (var_s1 != -1)) {
        temp_fp->f1C = 5;
        temp_a0_6 = request->option_count;
        var_v1_2 = 0;
        if (var_v1_2 < temp_a0_6) {
            var_a1_4 = request->candidate_indices;
            do {
                if (var_s1 == *var_a1_4) {
                    temp_fp->f20 = var_v1_2;
                    break;
                }
                var_v1_2 += 1;
                ++var_a1_4;
            } while (var_v1_2 < temp_a0_6);
        }
        if ((temp_fp->f2C > 0.0f) || (temp_fp->f30 > 0.0f)) {
            temp_fp->f2C = 0.0f;
            var_s1 = -1;
        }
    }
    return var_s1;
}
