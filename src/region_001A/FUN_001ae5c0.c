#include "m2c_prelude.h"
M2C_UNK FUN_001a8770();
M2C_UNK FUN_00226030();
M2C_UNK dispatch_character_audio_fade_mode();
M2C_UNK dispatch_character_operation_callback();
M2C_UNK memset_001258f8();
M2C_UNK select_character_audio_variant_and_request();
extern void *D_00470570;
void FUN_001ae5c0(void) {
    s8 sp80[0x10];
    s8 sp30[0x50];
    s32 sp20[4];
    s32 var_a3;
    s8 *var_a2;
    struct State { s8 pad[0x88D8]; s32 count; } *temp_s0;
    temp_s0 = D_00470570;
    *((s32 *) ((s8 *) temp_s0 + 0x88F8)) = 4;
    *((s32 *) ((s8 *) temp_s0 + 0x890C)) = 0;
    *((s32 *) ((s8 *) temp_s0 + 0x8910)) = 0;
    *((s32 *) ((s8 *) temp_s0 + 0x8908)) = 0;
    *((s32 *) ((s8 *) temp_s0 + 0x8918)) = 0;
    *((s8 *) ((s8 *) temp_s0 + 0x8AAE)) = 1;
    *((s8 *) ((s8 *) temp_s0 + 0x8AAF)) = 1;
    memset_001258f8(sp30, 0, 0x50);
    *(s32 *)(sp30 + 0x20) = 0;
    *(s32 *)(sp30 + 0x24) = 0;
    *(s32 *)(sp30 + 0x30) = 0;
    FUN_001a8770(1, sp30);
    *(s32 *)sp80 = 0;
    var_a3 = 0;
    if (var_a3 < temp_s0->count) {
        var_a2 = sp80;
        do {
            *(s32 *)sp80 |= 1 << var_a3;
            var_a3++;
            *(s16 *)(var_a2 + 8) = 2;
            var_a2 += 2;
        } while (var_a3 < temp_s0->count);
    }
    dispatch_character_operation_callback(0, sp80);
    if (*((s16 *) ((s8 *) temp_s0 + 0x7E2)) != 4) {
        sp20[0] = 1;
        FUN_00226030(0x27, sp20);
        FUN_00226030(0x14, (void *) 0);
        select_character_audio_variant_and_request(1, *((s8 *) ((s8 *) temp_s0 + 0x8AB7)));
    }
    dispatch_character_audio_fade_mode(*((s16 *) ((s8 *) temp_s0 + 0x7E6)));
}
