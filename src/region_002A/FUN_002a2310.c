#include "m2c_prelude.h"

M2C_UNK begin_fade_increment_with_callbacks();
extern void FUN_002a22c0();

s32 FUN_002a2310(void) {
    begin_fade_increment_with_callbacks(0xA, &FUN_002a22c0, 0);
    return 0;
}
