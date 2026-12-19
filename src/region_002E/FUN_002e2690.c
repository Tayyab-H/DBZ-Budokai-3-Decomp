#include "m2c_prelude.h"

M2C_UNK FUN_002e2290();
extern f32 D_004703BC;

void FUN_002e2690(u8 *arg0) {
    f32 temp_f1;
    u8 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x30);
    FUN_002e2290(temp_s0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 8) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 8) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(temp_s0, s8 *, 1) = 1;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
