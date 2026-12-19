#include "m2c_prelude.h"

s8 FUN_00218b60();
M2C_UNK dispatch_character_audio_fade_mode();
extern void *D_00470570;

s32 FUN_001cc020(void) {
    if (M2C_FIELD(D_00470570, s16 *, 0x7E6) != -1) {
        dispatch_character_audio_fade_mode(FUN_00218b60(M2C_FIELD(D_00470570, s16 *, 0x7E4), 1));
    }
    return 1;
}
