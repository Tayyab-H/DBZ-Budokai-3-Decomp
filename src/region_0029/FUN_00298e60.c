#include "m2c_prelude.h"

M2C_UNK FUN_002bfcf0();
M2C_UNK clear_mode_runtime_word_004708a4();
M2C_UNK clear_mode_runtime_word_004708b4();
M2C_UNK memset_001258f8();
extern u8 D_005AA550[];

void FUN_00298e60(void) {
    memset_001258f8(&D_005AA550, 0, 0xE30);
    clear_mode_runtime_word_004708b4();
    clear_mode_runtime_word_004708a4();
    FUN_002bfcf0();
}
