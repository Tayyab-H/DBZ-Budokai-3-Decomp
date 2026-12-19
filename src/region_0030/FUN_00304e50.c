#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern u8 D_005CA030[];
extern s32 D_00470974;

void FUN_00304e50(void) {
    D_00470974 = 0;
    memset_001258f8(&D_005CA030, 0, 0x6060);
}
