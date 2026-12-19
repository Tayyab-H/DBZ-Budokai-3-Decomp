#include "m2c_prelude.h"

s32 apply_character_animation_distance_delta(u8 *, s32, f32);
extern M2C_UNK D_004E0660[];

f32 FUN_001d6470(u8 *arg0, f32 fparg0)
{
    s32 var_s1;
    f32 temp_f0;
    f32 temp_f21;
    f32 var_f1;
    f32 var_f20;
    s32 temp_s3;
    s32 temp_a0;
    s32 var_s0;
    u8 temp_v1;
    u8 *temp_a0_2;
    u8 *var_v1;
    var_s1 = 0;
    var_v1 = *(u8 **)(arg0 + 0x1CF4);
    var_f20 = fparg0;
    if (0 < *(s16 *)(var_v1 + 0x34)) {
        var_s0 = 0;
        do {
            temp_a0 = *(s16 *)(var_v1 + var_s0 + 0x36);
            if (temp_a0 > 0) {
                temp_a0_2 = (u8 *)D_004E0660 + temp_a0 * 0x28;
                temp_v1 = *(u8 *)(temp_a0_2 + 0x15);
                switch (temp_v1) {
                case 18:
                    var_f1 = 0.01f * (100.0f - (f32)*(s16 *)(temp_a0_2 + 0x16) * (100.0f + *(f32 *)(arg0 + 0x1FB8)) / 100.0f);
                    if (!(var_f1 <= 1.0f)) {
                        var_f1 = 1.0f;
                    } else {
                        var_f1 = var_f1 < 0.0f ? 0.0f : var_f1;
                    }
                    var_f20 *= var_f1;
                    break;
                case 19:
                    temp_f0 = 0.01f * ((f32)*(s16 *)(temp_a0_2 + 0x16) * (100.0f + *(f32 *)(arg0 + 0x1FB8)) / 100.0f);
                    temp_f21 = var_f20 * temp_f0;
                    temp_s3 = (s32)(temp_f21 * temp_f0);
                    if (temp_s3 > 0) {
                        temp_f21 = temp_f21 * ((f32)apply_character_animation_distance_delta(arg0, 0, (f32)temp_s3) / (f32)temp_s3);
                        var_f20 -= temp_f21;
                    }
                    break;
                }
            }
            var_v1 = *(u8 **)(arg0 + 0x1CF4);
            var_s1 += 1;
            var_s0 += 2;
        } while (var_s1 < *(s16 *)(var_v1 + 0x34));
    }
    return var_f20;
}
