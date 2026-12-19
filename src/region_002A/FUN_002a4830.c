#include "m2c_prelude.h"

M2C_UNK FUN_002a0d20();

s32 FUN_002a4830(void *unused, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    FUN_002a0d20(M2C_FIELD(temp_v0, s32 *, 8), M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
