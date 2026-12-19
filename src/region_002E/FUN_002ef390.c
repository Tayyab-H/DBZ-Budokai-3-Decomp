#include "m2c_prelude.h"

M2C_UNK FUN_002ecfd0();
M2C_UNK FUN_002ee1c0();
extern f32 D_004703BC;

void FUN_002ef390(void *arg0) {
    f32 temp_f1;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    FUN_002ee1c0(temp_s0);
    FUN_002ecfd0(temp_s0, 1);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0x1C) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 0x1C) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(temp_s0, s16 *, 0) = 6;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
