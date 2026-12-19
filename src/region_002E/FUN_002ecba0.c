#include "m2c_prelude.h"

M2C_UNK FUN_001f5cb0();

void FUN_002ecba0(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10);
    if (M2C_FIELD(temp_a0, s32 *, 0x10) != 0) {
        FUN_001f5cb0(temp_a0);
    }
}
