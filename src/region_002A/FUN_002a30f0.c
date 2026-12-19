#include "m2c_prelude.h"

M2C_UNK FUN_002840b0();
extern void *D_004708D0;

s32 FUN_002a30f0(void) {
    FUN_002840b0(0);
    return M2C_FIELD(D_004708D0, s32 *, 0x64) = 1;
}
