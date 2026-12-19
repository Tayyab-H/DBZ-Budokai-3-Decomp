#include "m2c_prelude.h"

M2C_UNK FUN_001f0830();
M2C_UNK begin_fade_increment_and_set_ready();

void FUN_002e75f0(void *arg0) {
    FUN_001f0830(2, 0);
    begin_fade_increment_and_set_ready(0xA, 0);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
