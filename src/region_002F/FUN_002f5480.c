#include "m2c_prelude.h"

extern void *D_00470970;

s16 FUN_002f5480(void) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(D_00470970, void **, 0x10);
    if (temp_v0 == NULL) {
        return 0;
    }
    return M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x30), s16 *, 0xC0);
}
