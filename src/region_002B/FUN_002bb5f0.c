#include "m2c_prelude.h"

s64 FUN_002f5480();
M2C_UNK FUN_002f55e0();
extern void FUN_002bb650();

void FUN_002bb5f0(void *arg0) {
    void (*var_v1)();
    s64 temp_a0;

    temp_a0 = (s64) (FUN_002f5480() << 0x30) >> 0x30;
    if (temp_a0 == 4) {
        FUN_002f55e0(temp_a0);
        var_v1 = &FUN_002bb650;
        if (&FUN_002bb650 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (M2C_UNK *) var_v1;
    }
}
