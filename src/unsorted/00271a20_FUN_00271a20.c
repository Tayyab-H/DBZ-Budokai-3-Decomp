#include "m2c_prelude.h"

s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
extern void FUN_00271af0();

void FUN_00271a20(void *arg0) {
    void *var_v0;

    if (FUN_00283bf0() == 8) {
        var_v0 = (void *)&FUN_00271af0;
        M2C_FIELD(arg0, void **, 0x1C) = var_v0 == 0 ? 0 : var_v0;
        FUN_00283c20();
    }
}
