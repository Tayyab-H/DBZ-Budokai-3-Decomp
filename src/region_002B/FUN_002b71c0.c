#include "m2c_prelude.h"

void FUN_002b71c0(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_a0, s32 *, 0xBC) = 0;
    M2C_FIELD(temp_a0, s16 *, 0xB0) = 4;
}
