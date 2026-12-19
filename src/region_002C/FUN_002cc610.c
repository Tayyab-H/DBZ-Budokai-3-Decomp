#include "m2c_prelude.h"

M2C_UNK retire_tcb_records_by_masks();
extern s32 D_0047091C;

void FUN_002cc610(void) {
    if (D_0047091C != 0) {
        retire_tcb_records_by_masks(0x20, 0x400000, 0);
    }
}
