#include "m2c_prelude.h"

void FUN_001f5b50(u8 *arg0) {
    u8 *temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 **, 0x10);
    if (temp_v1 != NULL) {
        M2C_FIELD(temp_v1, s32 *, 0) = 0;
        M2C_FIELD(temp_v1, s16 *, 0xC) = 0;
    }
}
