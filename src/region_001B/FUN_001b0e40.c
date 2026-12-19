#include "m2c_prelude.h"

M2C_UNK FUN_001a8830();
M2C_UNK FUN_001c8e50();
M2C_UNK FUN_001e5860();
M2C_UNK FUN_001e9d60();
M2C_UNK FUN_00215aa0();
M2C_UNK FUN_0021c6a0();
M2C_UNK FUN_002cc4c0();
M2C_UNK background_render_empty_hook();
M2C_UNK clear_character_audio_stop_check_task();
M2C_UNK memset_001258f8();
M2C_UNK thunk_FUN_002360f0();
extern s32 D_00470570;
extern u8 D_00495B70[];

void FUN_001b0e40(void) {
    FUN_001c8e50();
    FUN_001a8830();
    FUN_001e5860();
    background_render_empty_hook();
    FUN_0021c6a0();
    FUN_00215aa0();
    FUN_001e9d60();
    clear_character_audio_stop_check_task();
    thunk_FUN_002360f0();
    FUN_002cc4c0();
    memset_001258f8(&D_00495B70, 0, 0x8AC0);
    D_00470570 = 0;
}
