#include "m2c_prelude.h"

M2C_UNK FUN_00209450();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_0046FE48;

void FUN_00244040(void) {
    retire_tcb_records_by_masks(0x400, 0x20000, 0);
    FUN_00209450(0x400008, 1);
    FUN_00209450(0x400010, 1);
    FUN_00209450(0x400020, 1);
    FUN_00209450(0x400040, 1);
    FUN_00209450(0x400080, 1);
    M2C_FIELD(D_0046FE48, s16 *, 0x3D0) = 0;
}
