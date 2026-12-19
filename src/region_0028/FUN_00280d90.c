#include "m2c_prelude.h"

void FUN_00280d90(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f1;

    M2C_FIELD(arg0, f32 *, 0x50) = fparg0;
    temp_f1 = (fparg0 - M2C_FIELD(arg0, f32 *, 0x4C)) / fparg1;
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + temp_f1);
}
