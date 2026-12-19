#include "m2c_prelude.h"

void FUN_002e6be0(void *arg0, f32 arg1);
extern f32 D_004703BC;
extern void FUN_002e75f0();

void FUN_002e7630(void *arg0) {
    M2C_UNK *var_v1;
    f32 temp_f1;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x30;
    FUN_002e6be0(temp_s0, M2C_FIELD(arg0, f32 *, 0x34) / 50.0f);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 4) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 4) = temp_f1;
    if (temp_f1 < 0.0f) {
        var_v1 = (M2C_UNK *)&FUN_002e75f0;
        if (&FUN_002e75f0 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
