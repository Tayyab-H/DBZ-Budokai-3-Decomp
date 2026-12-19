#include "m2c_prelude.h"

s32 gate_character_animation_event_action(void *, s32 selector);
extern u8 *D_00470570;

s32 FUN_001c7570(s32 arg0, s32 selector) {
    return gate_character_animation_event_action(D_00470570 + arg0 * 0x2020 + 0x830, selector);
}
