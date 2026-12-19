#include "m2c_prelude.h"

void FUN_002f9500(void *arg0, f32 fparg0, f32 fparg1) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_v1, f32 *, 0x18) = fparg0;
    M2C_FIELD(temp_v1, f32 *, 0x1C) = fparg1;
}
