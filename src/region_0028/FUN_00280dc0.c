#include "m2c_prelude.h"

extern void FUN_002807e0();

void FUN_00280dc0(void *arg0) {
    void *var_v1;

    M2C_FIELD(arg0, s8 *, 0x3C) = 3;
    var_v1 = &FUN_002807e0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    if (&FUN_002807e0 == NULL) {
        var_v1 = NULL;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
}
