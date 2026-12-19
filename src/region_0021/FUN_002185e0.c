#include "m2c_prelude.h"

M2C_UNK FUN_00216150();
M2C_UNK retire_tcb_records_by_masks();

void FUN_002185e0(void) {
    retire_tcb_records_by_masks(0x400, 0x40000, 0);
    FUN_00216150(-1);
}
