#include "m2c_prelude.h"

M2C_UNK FUN_00215230();
M2C_UNK FUN_00216150();
M2C_UNK or_shared_state_mask_group_b();

void FUN_00217d10(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
        FUN_00216150(M2C_FIELD(arg0, s32 *, 0x10));
        return;
    }
    FUN_00216150(-1);
    or_shared_state_mask_group_b(-1);
    FUN_00215230(-1, 0x10);
}
