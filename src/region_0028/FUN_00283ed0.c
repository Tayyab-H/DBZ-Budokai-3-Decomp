#include "m2c_prelude.h"

M2C_UNK FUN_00284130();
M2C_UNK FUN_00284380();
extern void *D_00470824;

void FUN_00283ed0(void) {
    if (M2C_FIELD(D_00470824, s32 *, 0x44) & 1) {
        FUN_00284380();
    }
    if (M2C_FIELD(D_00470824, s32 *, 0x44) & 2) {
        FUN_00284130();
    }
}
