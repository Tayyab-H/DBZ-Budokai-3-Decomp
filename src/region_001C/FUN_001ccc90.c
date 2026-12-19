#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001ccc90(void *arg0, void *arg1) {
    f32 var_f0;
    void *temp_v0;

    temp_v0 = M2C_FIELD(D_00470570, void **, 0x260);
    if (temp_v0 != NULL) {
        var_f0 = M2C_FIELD(temp_v0, f32 *, 0x18);
    } else {
        var_f0 = 0.0f;
    }
    M2C_FIELD(arg1, f32 *, 0x40) = var_f0;
    return 1;
}
