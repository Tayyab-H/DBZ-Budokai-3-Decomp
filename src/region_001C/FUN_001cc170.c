#include "m2c_prelude.h"

M2C_UNK advance_character_audio_resource_transition();
extern s32 D_00470570;

s32 FUN_001cc170(void *arg0, void *arg1) {
    advance_character_audio_resource_transition(D_00470570 + (*M2C_FIELD(arg1, s32 **, 0x2C) << 5) + 0x5C4);
    return 1;
}
