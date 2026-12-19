#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();

void FUN_002e95c0(u8 *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0);
    }
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}
