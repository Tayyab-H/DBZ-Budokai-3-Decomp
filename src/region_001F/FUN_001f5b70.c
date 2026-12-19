#include "m2c_prelude.h"

void FUN_001f5b70(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10);
    if (temp_a0 != NULL) {
        M2C_FIELD(temp_a0, s16 *, 0xC) = 1;
    }
}
