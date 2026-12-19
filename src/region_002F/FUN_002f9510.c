#include "m2c_prelude.h"

void FUN_002f9510(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_v1, f32 *, 0x28) = fparg0;
    temp_f1 = (fparg0 - M2C_FIELD(temp_v1, f32 *, 0x24)) / fparg1;
    M2C_FIELD(temp_v1, f32 *, 0x2C) = temp_f1;
    M2C_FIELD(temp_v1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_v1, f32 *, 0x24) + temp_f1);
}
