#include "m2c_prelude.h"

void FUN_002b7200(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_v1, f32 *, 0xE4) = fparg0;
    temp_f1 = (fparg0 - M2C_FIELD(temp_v1, f32 *, 0xE0)) / fparg1;
    M2C_FIELD(temp_v1, f32 *, 0xE8) = temp_f1;
    M2C_FIELD(temp_v1, f32 *, 0xE0) = (f32) (M2C_FIELD(temp_v1, f32 *, 0xE0) + temp_f1);
}
