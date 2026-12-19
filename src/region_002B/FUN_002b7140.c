#include "m2c_prelude.h"

M2C_UNK FUN_002b6dc0();

void FUN_002b7140(void *arg0) {
    s16 temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s16 *, 0xB6);
    if (temp_a1 != -1) {
        FUN_002b6dc0(arg0, temp_a1);
    }
}
