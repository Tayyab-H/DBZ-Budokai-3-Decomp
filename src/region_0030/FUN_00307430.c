#include "m2c_prelude.h"

M2C_UNK FUN_002bd510();
M2C_UNK FUN_002bfd90();
M2C_UNK retire_tcb_record();
extern s32 D_00470984;

void FUN_00307430(void) {
    if (D_00470984 != 0) {
        retire_tcb_record(D_00470984);
        D_00470984 = 0;
    }
    FUN_002bd510();
    FUN_002bfd90();
}
