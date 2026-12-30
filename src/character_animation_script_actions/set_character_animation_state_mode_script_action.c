#include "m2c_prelude.h"
typedef struct { u8 pad[0x8934]; u8 *actors[2]; } BattleActors;
extern BattleActors *D_00470570;
void FUN_001d7cc0(u8 *, s32);
u32 set_character_animation_state_mode_script_action(u64 unused, u8 *context)
{
    const u32 *args = *(const u32 **)(context + 0x2C);
    u8 *state=D_00470570->actors[args[1]]; enum { MODE_OFF = 0, MODE_ON = 1 }; s32 mode = args[0] ? MODE_ON : MODE_OFF; FUN_001d7cc0(state,mode);
    return 1;
}