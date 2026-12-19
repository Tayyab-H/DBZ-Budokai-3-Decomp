#include "m2c_prelude.h"

void * FUN_0020a720();

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14], gap at: 0x8. */
s32 FUN_00260160(void *arg0, void *arg1) {
    f32 temp_f20;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    temp_f20 = M2C_FIELD(temp_v0, f32 *, 0);
    temp_v0_2 = FUN_0020a720(M2C_FIELD(temp_v0, s32 *, 4));
    M2C_FIELD(temp_v0_2, f32 *, 8) = temp_f20;
    M2C_FIELD(temp_v0_2, f32 *, 0x18) = temp_f20;
    return 1;
}
