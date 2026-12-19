#include "m2c_prelude.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
s32 FUN_001c7570(s32, s32);
s32 FUN_0021c620(u32);
s32 FUN_0021c660(s32);
s32 FUN_0023f3f0(void *, s32, u8 *, s32);
s32 find_character_animation_scale_key_index(s32);
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
extern f32 D_00470710;
extern f32 D_004E0614[];
extern s8 D_0058BB30[];
extern s8 D_0058BB31[];
extern s8 D_0058BB32[];
extern s8 D_0058BB33[];

typedef struct {
    s8 step;
    s8 page_step;
    s8 confirm;
    s8 cancel;
    u8 other_controls[3];
} AnimationInput;

typedef struct {
    s8 page_step;
    s8 confirm;
    s8 cancel;
    u8 other_controls[3];
} AnimationPagingInput;

typedef struct {
    u8 reserved00[0x34];
    s16 selector;
    s16 frame;
    u8 cue;
    u8 remaining[7];
} AnimationSelectorResult;

typedef struct {
    u8 unknown00[0xA];
    s16 index;
    u8 unknown0C[4];
    s16 direction;
    u8 unknown12[2];
    s32 base;
    s32 count;
    f32 elapsed;
    u8 unknown20[4];
    f32 repeat_elapsed;
} AnimationCursor;

static inline u8 *animation_bank_resource(u8 *context, s32 byte_offset) {
    return *(u8 **)((u8 *)((u32)byte_offset + (u32)context) + 0xEC0);
}

s32 FUN_00221e10(u8 *arg0) {
    const AnimationInput *input = (const AnimationInput *)D_0058BB30;
    AnimationCursor *cursor = (AnimationCursor *)arg0;
    f32 temp_f1;
    s32 var_a0;
    s32 step_delta;
    s32 page_delta;
    s32 var_v1;
    s64 widened_key;
    s32 temp_s3, temp_s2, var_s1;
    s32 temp_v0;
    u8 *temp_s0;
    u8 *temp_s5;

    temp_s0 = D_0046FDFC;
    temp_s3 = (s16)((var_v1 = M2C_FIELD(temp_s0, s16 *, 0xE42)) != -1
        ? var_v1 : M2C_FIELD(temp_s0, s16 *, 0xE40));
    find_character_animation_scale_key_index(temp_s3);
    FUN_0021c660(temp_s3);
    temp_s5 = (u8 *)(u32)FUN_0021c620(temp_s3);
    temp_s2 = cursor->count;
    var_s1 = cursor->base + cursor->index;
    if (var_s1 >= temp_s2) {
        var_s1 -= temp_s2;
    }
    cursor->elapsed += D_00470710;
    if (cursor->direction & 3) {
        temp_f1 = cursor->repeat_elapsed + D_00470710;
        cursor->repeat_elapsed = temp_f1;
        if (!(temp_f1 <= 8.0f)) {
            cursor->direction = 0;
        }
    }
    if (temp_s2 <= 0) {
        if (*D_0058BB33 || *D_0058BB32) return -1;
        return -2;
    }
    if ((*D_0058BB32) != 0) {
        if (temp_s2 > 6) {
            AnimationSelectorResult sp70;
            s32 resource_offset = temp_s3 * 4;
            FUN_0023f3f0(&sp70, temp_s3, animation_bank_resource(temp_s0, resource_offset), var_s1);
            temp_v0 = FUN_001c7570(M2C_FIELD(temp_s0, s16 *, 0xE42), sp70.selector);
            var_a0 = D_00470570 != NULL ? M2C_FIELD(D_00470570, s16 *, 0x7E2) : -1;
            if (var_a0 != 3) goto commit_selection;
            if (temp_v0 != 2) goto deny_selection;
        commit_selection:
            M2C_FIELD(temp_s5, s32 *, 0x1C) = var_s1;
            return M2C_FIELD(temp_s5, s32 *, 0x1C);
        deny_selection:
            FUN_00143f20(0, 0, (*D_004E0614));
            if (!((*D_004E0614) <= 0.0f)) {
                FUN_00143d60(0, 0, 6, 0);
            }
            return -2;
        }
        return (s32) M2C_FIELD(arg0, s16 *, 0xA);
    }
    if ((*D_0058BB33) != 0) {
        if (temp_s2 > 6) {
            M2C_FIELD(temp_s5, s32 *, 0x1C) = var_s1;
        }
        return -1;
    }
    if ((step_delta = ((const AnimationInput *)D_0058BB30)->step) != 0) {
        cursor->index = (s16)(cursor->index - (s8)step_delta);
        if (((const AnimationInput *)D_0058BB30)->step > 0) {
            cursor->direction = 1;
        } else {
            cursor->direction = 2;
        }
        cursor->repeat_elapsed = 0.0f;
        if (temp_s2 > 6) {
            if (cursor->index < 0) {
                cursor->index = 0;
                cursor->base = (s32) (cursor->base - 1);
                if (cursor->base < 0) {
                    cursor->base = (s32) (temp_s2 - 1);
                }
            }
            if (cursor->index >= 6) {
                cursor->index = 5;
                cursor->base = (s32) (cursor->base + 1);
                if (cursor->base >= temp_s2) {
                    cursor->base = 0;
                }
            }
        } else {
            if (cursor->index >= temp_s2) {
                cursor->index = 0;
            }
            if (cursor->index < 0) {
                cursor->index = (s16) (temp_s2 - 1);
            }
        }
        FUN_00143f20(0, 0, (*D_004E0614));
        if (!((*D_004E0614) <= 0.0f)) {
            FUN_00143d60(0, 0, 2, 0);
        }
    }
    if ((page_delta = ((const AnimationPagingInput *)D_0058BB31)->page_step) != 0) {
        if ((s8)page_delta > 0) {
            cursor->direction = 2;
        } else {
            cursor->direction = 1;
        }
        cursor->repeat_elapsed = 0.0f;
        if (temp_s2 > 6) {
            cursor->base = (s32) (cursor->base + ((((const AnimationPagingInput *)D_0058BB31)->page_step) * 6));
            while (cursor->base >= temp_s2) {
                cursor->base -= temp_s2;
            }
            while (cursor->base < 0) {
                cursor->base += temp_s2;
            }
        } else if ((((const AnimationPagingInput *)D_0058BB31)->page_step) < 0) {
            cursor->index = 0;
        } else {
            cursor->index = (s16) (temp_s2 - 1);
        }
        FUN_00143f20(0, 0, (*D_004E0614));
        if (!((*D_004E0614) <= 0.0f)) {
            FUN_00143d60(0, 0, 2, 0);
        }
    }
    return -2;
}
