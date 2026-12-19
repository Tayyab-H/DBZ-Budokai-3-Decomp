#include "m2c_prelude.h"

M2C_UNK test_character_animation_event_condition();
extern u8 *D_00470570;
extern s32 D_00470578;
extern s32 D_0047057C;

s32 FUN_001cb4a0(u8 *arg0) {
    switch (D_00470578) {                           /* irregular */
    case 0:
        return 3;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        test_character_animation_event_condition(M2C_FIELD(D_00470570, s32 *, 0x8934), D_0047057C, 0);
        return 1;
    default:
        return 6;
    }
}
