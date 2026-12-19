#include "m2c_prelude.h"

M2C_UNK FUN_0020f040();

s32 FUN_0025f6f0(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    FUN_0020f040(M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
