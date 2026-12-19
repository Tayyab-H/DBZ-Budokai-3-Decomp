#include "m2c_prelude.h"

M2C_UNK FUN_0020f090();

s32 FUN_0025f720(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    FUN_0020f090(M2C_FIELD(temp_v0, s32 *, 8), M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
