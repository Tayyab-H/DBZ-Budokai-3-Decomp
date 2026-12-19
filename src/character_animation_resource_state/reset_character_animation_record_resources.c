#include "m2c_prelude.h"

M2C_UNK FUN_00144430();
M2C_UNK reset_character_animation_track_selection();
M2C_UNK reset_character_audio_resource_request_state();
extern s32 D_00470570;

void reset_character_animation_record_resources(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        reset_character_audio_resource_request_state(D_00470570 + ((M2C_FIELD(arg0, s32 *, 0x1350) + 3) << 5) + 0x5C4);
    }
    if (M2C_FIELD(arg0, s32 *, 0x1A70) >= 0) {
        FUN_00144430(arg0 + 0x1A70);
        M2C_FIELD(arg0, s32 *, 0x1A70) = -1;
    }
    reset_character_animation_track_selection(arg0 + 0x650);
}
