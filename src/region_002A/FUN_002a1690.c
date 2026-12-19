#include "m2c_prelude.h"

M2C_UNK FUN_00284040();
M2C_UNK FUN_00284050();
M2C_UNK FUN_00284130();
M2C_UNK FUN_00284380();
s32 FUN_002a1020();
extern void FUN_002a1640();

void FUN_002a1690(void *arg0) {
    void (*var_v0)();

    FUN_00284380();
    FUN_00284130();
    if (FUN_002a1020(4) == 0) {
        var_v0 = &FUN_002a1640;
        if (&FUN_002a1640 == NULL) {
            var_v0 = NULL;
        }
        M2C_FIELD(arg0, void (**)(), 0x1C) = var_v0;
        FUN_00284050(0);
        FUN_00284040(0x98967F);
    }
}
