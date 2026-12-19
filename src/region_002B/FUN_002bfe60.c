#include "m2c_prelude.h"

M2C_UNK FUN_00215900();
M2C_UNK FUN_00244150();
M2C_UNK FUN_002be320();
M2C_UNK FUN_002beb50();
M2C_UNK FUN_002ca4a0();
extern void *D_0047011C;

void FUN_002bfe60(s32 arg0) {
    if ((arg0 == 0) || (M2C_FIELD(D_0047011C, s32 *, 0x1C4) != 0)) {
        return;
    }
    FUN_00215900();
    FUN_00244150();
    FUN_002be320(arg0);
    FUN_002beb50();
    FUN_002ca4a0();
    M2C_FIELD(D_0047011C, s32 *, 0x1C4) = 1;
    M2C_FIELD(D_0047011C, s32 *, 0x1CC) = arg0;
}
