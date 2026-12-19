#include "m2c_prelude.h"

M2C_UNK FUN_00284090();
M2C_UNK FUN_00284130();
M2C_UNK FUN_00284380();
s32 FUN_002a1020();
M2C_UNK retire_tcb_record();
extern void *D_004708D0;

void FUN_002a1640(s32 arg0) {
    void *temp_s0;

    FUN_00284380();
    FUN_00284130();
    if (FUN_002a1020(5) == 0) {
        temp_s0 = D_004708D0;
        retire_tcb_record(arg0);
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        FUN_00284090(0);
    }
}
