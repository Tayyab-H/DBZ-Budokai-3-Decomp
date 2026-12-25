#include "m2c_prelude.h"

typedef struct SelectionDecode SelectionDecode;
s32 FUN_002f57e0(SelectionDecode *, s32 (*)[8]);
M2C_UNK FUN_002f66e0();
M2C_UNK FUN_002f69e0();

s32 FUN_002f6e00(SelectionDecode *arg0) {
    s32 sp20[8];

    FUN_002f69e0(&sp20, arg0);
    FUN_002f66e0(&sp20);
    return FUN_002f57e0(arg0, &sp20);
}
