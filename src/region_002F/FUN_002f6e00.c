#include "m2c_prelude.h"

M2C_UNK FUN_002f57e0();
M2C_UNK FUN_002f66e0();
M2C_UNK FUN_002f69e0();

void FUN_002f6e00(s32 arg0) {
    s32 sp20[8];

    FUN_002f69e0(&sp20, arg0);
    FUN_002f66e0(&sp20);
    FUN_002f57e0(arg0, &sp20);
}
