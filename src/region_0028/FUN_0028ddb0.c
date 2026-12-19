#include "m2c_prelude.h"

extern f32 D_00470884;
extern s32 D_00470894;

void FUN_0028ddb0(void *arg0) {
    s32 var_v1;

    if (D_00470884 == 0.0f) {
        var_v1 = D_00470894;
        if (var_v1 == 0) {
            var_v1 = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x1C) = var_v1;
    }
}
