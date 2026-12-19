#include "m2c_prelude.h"

extern s32 D_00470900;
extern void FUN_002b3d90();

void FUN_002b3d40(void *arg0) {
    M2C_UNK *var_v1;

    if (M2C_FIELD((D_00470900 + (M2C_FIELD(arg0, s32 *, 0x30) * 0x1C8)), s32 *, 0x54) == 5) {
        var_v1 = &FUN_002b3d90;
        if (&FUN_002b3d90 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
