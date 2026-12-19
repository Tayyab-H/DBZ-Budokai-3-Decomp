#include "m2c_prelude.h"

M2C_UNK FUN_001f0810();
s32 FUN_0022bf80();
extern u8 *D_004708BC;

void FUN_0029c290(void *arg0) {
    s32 *tbl = (s32 *)D_004708BC;
    if (FUN_0022bf80(tbl[tbl[0xB0 / 4] + 0x78 / 4]) == 0xFF) {
        FUN_001f0810(-1, 0);
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
