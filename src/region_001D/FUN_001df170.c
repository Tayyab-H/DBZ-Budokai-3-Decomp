#include "m2c_prelude.h"

void FUN_001d5c40(u8 *);
M2C_UNK FUN_001d6170();
M2C_UNK FUN_001e2290();
M2C_UNK advance_character_animation_transition_timer();
extern void *D_00470570;

void FUN_001df170(s32 arg0) {
    void *temp_s0;

    temp_s0 = D_00470570;
    FUN_001e2290();
    if ((M2C_FIELD(temp_s0, s8 *, 0x8AAD) == 0) && (M2C_FIELD(temp_s0, s32 *, 0x88F8) == 4)) {
        FUN_001d6170(arg0);
        FUN_001d5c40((u8 *)(u32)arg0);
        advance_character_animation_transition_timer(arg0);
    }
}
