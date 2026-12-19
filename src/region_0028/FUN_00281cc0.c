#include "m2c_prelude.h"

M2C_UNK FUN_002811d0();
extern f32 D_004703BC;

void FUN_00281cc0(void *arg0) {
    f32 temp_f1;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    FUN_002811d0(temp_s0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0xC) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 0xC) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(temp_s0, s8 *, 2) = 5;
        M2C_FIELD(temp_s0, s8 *, 3) = 1;
    }
}
