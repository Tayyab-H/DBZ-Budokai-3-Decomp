#include "m2c_prelude.h"

M2C_UNK dispatch_character_animation_action();

void FUN_001cb010(void *arg0) {
    s32 *p = (s32 *)((u8 *)arg0 + 0x3C);
    dispatch_character_animation_action(p[0], p[1]);
}
