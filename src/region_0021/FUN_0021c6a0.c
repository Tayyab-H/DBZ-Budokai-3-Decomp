#include "m2c_prelude.h"

M2C_UNK FUN_0021ca20();
M2C_UNK memset_001258f8();
extern s32 D_0046FDFC;

void FUN_0021c6a0(void) {
    s32 temp_s0;

    temp_s0 = D_0046FDFC;
    FUN_0021ca20();
    memset_001258f8(temp_s0, 0, 0xF00);
}
