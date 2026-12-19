#include "m2c_prelude.h"

M2C_UNK begin_fade_increment_with_callbacks();
extern void FUN_001f0820();

void FUN_001f0810(s32 arg0, s32 arg1) {
    begin_fade_increment_with_callbacks(arg0, &FUN_001f0820, arg1);
}
