#include "m2c_prelude.h"

M2C_UNK FUN_0021b130();
M2C_UNK FUN_0023fbb0();
extern void *D_00470570;
extern s32 D_00470680;

void FUN_0021b810(void) {
    if ((M2C_FIELD(D_00470570, s8 *, 0x8975) != 1) && (D_00470680 & 0x80000000)) {
        FUN_0021b130(D_00470680);
        FUN_0023fbb0();
    }
}
