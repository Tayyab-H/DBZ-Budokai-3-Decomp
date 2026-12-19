#include "m2c_prelude.h"

M2C_UNK FUN_002e0c40();
M2C_UNK FUN_002e3ef0();
M2C_UNK retire_tcb_record();
extern s32 D_00470950;

void FUN_002ea080(void) {
    FUN_002e3ef0();
    FUN_002e0c40();
    retire_tcb_record(D_00470950);
    D_00470950 = 0;
}
