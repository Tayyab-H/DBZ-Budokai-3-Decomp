#include "m2c_prelude.h"

M2C_UNK FUN_002a0cb0();

s32 FUN_002a47b0(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    FUN_002a0cb0(M2C_FIELD(temp_v0, s32 *, 8), M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
