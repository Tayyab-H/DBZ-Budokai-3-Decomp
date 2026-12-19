#include "m2c_prelude.h"

M2C_UNK FUN_0029a9f0();
M2C_UNK FUN_002a5b00();
extern void *D_004708D0;

void FUN_002a89d0(void) {
    void *temp_s0;

    temp_s0 = D_004708D0;
    if (M2C_FIELD(temp_s0, s32 *, 8) != 0) {
        FUN_002a5b00();
    }
    if (M2C_FIELD(temp_s0, s32 *, 0x124) >= 0) {
        FUN_0029a9f0();
    }
}
