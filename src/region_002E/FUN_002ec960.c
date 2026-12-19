#include "m2c_prelude.h"

M2C_UNK FUN_002bd660();
extern void FUN_002ec850();

void FUN_002ec960(void *arg0) {
    void (*var_v1)();

    FUN_002bd660(0xB000, 0x80000);
    var_v1 = FUN_002ec850;
    if (FUN_002ec850 == NULL) {
        var_v1 = NULL;
    }
    M2C_FIELD(arg0, void (**)(), 0x1C) = var_v1;
}
