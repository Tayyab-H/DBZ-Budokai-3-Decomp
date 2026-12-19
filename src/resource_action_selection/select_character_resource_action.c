#include "m2c_prelude.h"

typedef struct {
    u8 pad_d4[0xD4]; f32 height_scale;
    u8 pad_654[0x654-0xD8]; f32 height;
    u8 pad_ba4[0xBA4-0x658]; s32 mode;
    u8 pad_cac[0xCAC-0xBA8]; s16 state;
    u8 pad_1350[0x1350-0xCAE]; s32 other_character;
    u8 pad_17ac[0x17AC-0x1354]; s32 phase;
    u8 pad_17d0[0x17D0-0x17B0]; f32 distance0, distance1;
    u8 pad_17e0[0x17E0-0x17D8]; f32 alternate;
    u8 pad_1a40[0x1A40-0x17E4]; f32 direction;
    u8 pad_1ff9[0x1FF9-0x1A44]; s8 filter_flag;
    u8 pad_2010[0x2010-0x1FFA]; s8 has_alternate;
} ActionActor;

static inline f32 selected_limit(const ActionActor *actor, f32 direction, int alternate)
{
    if (direction > 0.0f) return actor->distance1;
    return alternate ? actor->alternate : actor->distance0;
}

typedef struct {
    u8 selector;
    u8 weights[3];
    const char *script;
} ActionCandidate;

typedef struct { u8 pad[0x102]; u8 lower, upper, chance_normal, chance_phase, chance_special, chance_limits; } ActionConfig;
typedef struct { u8 pad[8]; s8 radius, phase_a, phase_b; } ActionThresholds;
typedef struct {
    u8 pad8[8]; const ActionConfig *config;
    const ActionThresholds *thresholds;
    const ActionCandidate *candidates;
    u8 pad42[0x42-0x14]; s8 selected; u8 reserved43;
    const char *cursor; f32 delay, limit;
    u8 padC0[0xC0-0x50];
} ActionRecord;

s32 FUN_001c7570(s32 character, s32 selector);
s32 advance_character_resource_action_script(u8 *);
u32 advance_pseudorandom_state(s32);
s32 allocate_16byte_aligned_block(s32);
s32 evaluate_resource_action_limits(ActionActor *, s32 *);
s32 is_phase_in_window_centered_at_180(s32, f32);
f32 measure_maximum_context_planar_distance(const void *);
f32 parse_resource_decimal_float(const char *, const char **);
extern s8 D_0044FAB0[];
extern s8 D_0044FB30[];
extern f32 D_0046FE30;
extern u8 *D_00470570;
extern u8 D_0058BBB0[];

s32 select_character_resource_action(u8 *arg0) {
    const ActionThresholds *temp_fp;
    ActionRecord *sp130;
    const ActionThresholds *sp120;
    s32 sp110;
    s32 *sp100;
    s32 *spF0;
    s32 spE0;
    s32 spD0;
    const ActionCandidate *spC0;
    u32 spB0;
    u8 *sp148;
    const char *sp14C;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f1;
    f32 height_gap, height_adjustment;
    f32 var_f20;
    f32 var_f22;
    f32 var_f22_2;
    f32 var_f21;
    f32 var_f21_2;
    s32 temp_a1;
    const char *var_s0;
    ActionActor *temp_s4;
    s32 temp_s3;
    s32 temp_s2;
    const ActionCandidate *var_s1;
    s32 var_a0;
    s32 var_a3;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    const char *var_a1_3;
    s32 temp_v0_5;
    s32 temp_v1_2;
    s32 temp_v1_3;
    const char *var_a1;
    s32 var_a2;
    u32 var_v1_2;
    u32 random_draw;
    u8 temp_v1;
    u32 var_s1_2;
    u32 var_s6;
    const s8 *command_for_state;
    const ActionRecord *opposing_record;
    ActionActor *temp_s7;
    u8 *temp_v0;

    sp148 = arg0;
    temp_v0 = D_00470570 + M2C_FIELD(arg0, s8 *, 6) * 0x2020;
    temp_s7 = M2C_FIELD(temp_v0, ActionActor **, 0x1B84);
    temp_s4 = (ActionActor *)(temp_v0 + 0x830);
    temp_a1 = M2C_FIELD(temp_v0, s32 *, 0x1B80);
    sp130 = (ActionRecord *)(D_0058BBB0 + temp_a1 * 0xC0);
    var_s0 = (const char *)sp130->config;
    temp_fp = sp130->thresholds;
    var_s1 = sp130->candidates;
    opposing_record = (const ActionRecord *)(D_0058BBB0 + temp_s7->other_character * 0xC0);
    sp120 = opposing_record->thresholds;
    if (var_s1 != NULL && var_s1->selector != 0) goto have_candidates;
    return -2;
    have_candidates:
    {
        sp110 = (s32) temp_s7->state;
        var_s6 = ((const ActionConfig *)var_s0)->chance_normal;
        temp_s3 = is_phase_in_window_centered_at_180(temp_s7->phase, 180.0f);
        temp_s2 = is_phase_in_window_centered_at_180(temp_s4->phase, 180.0f);
        temp_f1 = temp_s4->direction;
        var_s5 = 0;
        var_f20 = selected_limit(temp_s4, temp_f1, 0);
        if (temp_s4->has_alternate != 0) {
            var_f0 = selected_limit(temp_s4, temp_f1, 1);
            var_f20 = (var_f20 > var_f0) ? var_f20 :
                ((temp_f1 > 0.0f) ? temp_s4->distance1 : temp_s4->alternate);
        }
    select_chance:
        if (sp110 == 0x10) {
            var_s6 = ((const ActionConfig *)var_s0)->chance_special;
        } else if (temp_s3 != 0) {
            var_s6 = ((const ActionConfig *)var_s0)->chance_phase;
            var_s5 = 1;
        } else if ((*(&(*D_0044FAB0) + sp110) == 7) && (evaluate_resource_action_limits(temp_s7, 0) != 0)) {
            var_s6 = ((const ActionConfig *)var_s0)->chance_limits;
            var_s5 = 2;
        }
        if ((advance_pseudorandom_state(0x20) / 10U) % 100U >= var_s6) {
            return -2;
        }
        var_v1 = 0;
        if (var_s1->selector != 0) {
            do {
                var_s1 += 1;
                var_v1 += 1;
            } while (var_s1->selector != 0);
        }
        sp100 = (s32 *)allocate_16byte_aligned_block(var_v1 * 4);
        spC0 = sp130->candidates;
        spF0 = sp100;
        spE0 = (s32) ((const ActionConfig *)var_s0)->lower;
        spD0 = (s32) ((const ActionConfig *)var_s0)->upper;
        if ((spB0 = 0, spC0->selector) != 0) {
            command_for_state = D_0044FB30 + sp110;
            do {
                *spF0 = 0;
                temp_v1 = spC0->selector;
                if (((s32) temp_v1 >= spE0) && !((s32) temp_v1 > spD0)) {
                    var_s1_2 = spC0->weights[var_s5];
                    var_s0 = spC0->script;
                    goto command_test;
                    do {
                        switch (temp_v1_2) {        /* switch 1; irregular */
                        case 0x23:                  /* switch 1 */
                            var_s0 += 1;
                            var_a3 = 1;
                            do {
                                temp_v0_5 = *var_s0;
                                switch (temp_v0_5) { /* switch 2; irregular */
                                case 0x47:          /* switch 2 */
                                    var_s0 += 1;
                                    if (temp_s4->filter_flag != 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x41:          /* switch 2 */
                                    var_s0 += 1;
                                    if (temp_s4->filter_flag == 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x46:          /* switch 2 */
                                    var_s0 += 1;
                                    if (temp_s2 != 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x42:          /* switch 2 */
                                    var_s0 += 1;
                                    if (temp_s2 == 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x5F:          /* switch 2 */
                                case 0x2A:          /* switch 2 */
                                    var_a3 = 0;
                                    break;
                                default:            /* switch 2 */
                                    var_s0 += 1;
                                    break;
                                }
                            } while (var_a3 != 0);
                            break;
                        case 0x2A:                  /* switch 1 */
                            var_s0 += 1;
                            var_v0 = -1;
                            var_a3 = 1;
                            do {
                                temp_v1_2 = *var_s0;
                                switch (temp_v1_2) {  /* switch 3; irregular */
                                case 0x4E:          /* switch 3 */
                                    if (var_s5 == 2) {
                                        var_s0 += 1;
                                        var_v0 = 1;
                                    } else {
                                    case 0x53:      /* switch 3 */
                                    case 0x47:      /* switch 3 */
                                    case 0x41:      /* switch 3 */
                                    case 0x44:      /* switch 3 */
                                    case 0x57:      /* switch 3 */
                                        if (var_v0 != 1) {
                                            if (*command_for_state == temp_v1_2) {
                                                var_v0 = 1;
                                            } else {
                                                var_v0 = 0;
                                            }
                                        }
                                        var_s0 += 1;
                                    }
                                    break;
                                case 0x46:          /* switch 3 */
                                    var_s0 += 1;
                                    if (temp_s3 != 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x42:          /* switch 3 */
                                    var_s0 += 1;
                                    if (temp_s3 == 0) {
                                        var_s1_2 = 0;
                                    }
                                    break;
                                case 0x5F:          /* switch 3 */
                                case 0x23:          /* switch 3 */
                                    var_a3 = 0;
                                    break;
                                default:            /* switch 3 */
                                    var_s0 += 1;
                                    break;
                                }
                            } while (var_a3 != 0);
                            if (var_v0 == 0) {
                                var_s1_2 = 0;
                            }
                            break;
                        case 0x4D:                  /* switch 1 */
                            var_s0 += 1;
                            var_a0 = 0;
                            goto digit_test;
                            do {
                                var_s0 += 1;
                                if (temp_s4->mode == (temp_v1_3 - '0')) {
                                    var_a0 = 1;
                                }
                            digit_test:
                                temp_v1_3 = *var_s0;
                            } while ((temp_v1_3 >= '0') && (temp_v1_3 <= '9'));
                            if (var_a0 == 0) {
                                var_s1_2 = 0;
                            }
                            break;
                        case 0x46:                  /* switch 1 */
                            var_s0 += 1;
                            var_f22 = 0.0f;
                            var_f21 = 7000.0f;
                            if (*var_s0 != '-') {
                                temp_f0 = parse_resource_decimal_float(var_s0, &sp14C);
                                var_s0 = sp14C;
                                var_f22 = 1000.0f * temp_f0;
                            }
                            if (*var_s0 != 0x2D) {
                                temp_f0_2 = 1000.0f * parse_resource_decimal_float(var_s0 + 1, &sp14C);
                                if (!(temp_f0_2 < 0.0f)) {
                                    var_f21 = temp_f0_2;
                                }
                                var_s0 = sp14C;
                            }
                            if (!(var_f22 <= var_f20) || (var_f21 < var_f20)) {
                                var_s1_2 = 0;
                            }
                            break;
                        case 0x44:                  /* switch 1 */
                            var_f22_2 = 0.0f;
                            var_f21_2 = (f32) sp120->radius + parse_resource_decimal_float(var_s0 + 1, &sp14C);
                            var_f21_2 = (*sp14C == '-') ?
                                (var_f22_2 = var_f21_2, (f32) sp120->radius + parse_resource_decimal_float(sp14C + 1, &sp14C)) :
                                var_f21_2;
                            temp_f0_3 = measure_maximum_context_planar_distance(0);
                            if ((temp_f0_3 < var_f22_2) || !(temp_f0_3 <= var_f21_2)) {
                                var_s1_2 = 0;
                            }
                            var_s0 = sp14C;
                            break;
                        case 0x48:                  /* switch 1 */
                            if (sp110 != 0x10) {
                                var_s1_2 = 0;
                            } else {
                                temp_f0_4 = parse_resource_decimal_float(var_s0 + 1, &sp14C);
                                var_s0 = sp14C;
                                height_gap = temp_s7->height - temp_s4->height;
                                if (temp_s3 != 0) {
                                    var_f1 = (f32)temp_fp->phase_b / 16.0f;
                                    temp_f0_4 += var_f1;
                                } else {
                                    var_f1 = (f32)temp_fp->phase_a / 16.0f;
                                    temp_f0_4 += var_f1;
                                }
                                height_adjustment = temp_s7->height_scale * D_0046FE30;
                                if (height_gap < temp_f0_4 - height_adjustment) {
                                    var_s1_2 = 0;
                                }
                            }
                            break;
                        case 0x53:                  /* switch 1 */
                            temp_f0_5 = parse_resource_decimal_float(var_s0 + 1, &sp14C);
                            var_s0 = sp14C;
                            if (FUN_001c7570(temp_s4->other_character, (s32)temp_f0_5) == 0) {
                                var_s1_2 = 0;
                            }
                            break;
                        case '_':
                        default:                    /* switch 1 */
                            var_s0 += 1;
                            break;
                        }
                    command_test:
                        temp_v1_2 = *var_s0;
                    } while ((temp_v1_2 != 'A') && (var_s1_2 != 0));
                    *spF0 = (s32) var_s1_2;
                    spB0 += var_s1_2;
                }
                spC0 += 1;
                ++spF0;
            } while (spC0->selector != 0);
        }
        if (spB0 == 0) {
            return -2;
        }
        var_v1_2 = (advance_pseudorandom_state(0x20) / 10U) % spB0;
        var_a1 = (const char *)sp130->candidates;
        var_a0 = 0;
loop_144:
        var_v1_2 -= *sp100;
        if ((s32) var_v1_2 >= 0) {
            var_a1 += sizeof(ActionCandidate);
            var_a0 += 1;
            ++sp100;
            goto loop_144;
        }
        var_a1 = ((const ActionCandidate *)var_a1)->script;
        var_a2 = *var_a1;
        if (var_a2 == 0x23) {
            ++var_a1;
            goto scan_hash_marker;
        next_hash_marker:
            ++var_a1;
        scan_hash_marker:
            var_a2 = *var_a1;
            if (var_a2 == '*') goto after_hash_marker;
            if (var_a2 != '_') goto next_hash_marker;
        after_hash_marker:;
        }
        if (var_a2 == 0x2A) {
            ++var_a1;
            if (*var_a1 != '_') {
                do {
                    ++var_a1;
                } while (*var_a1 != '_');
            }
            ++var_a1;
        }
        while (*var_a1 != 'D') {
            ++var_a1;
        }
        sp130->selected = (s8)var_a0;
        sp130->cursor = var_a1;
        sp130->limit = 0.0f;
        sp130->delay = 0.0f;
        return advance_character_resource_action_script(sp148);
    }
}
