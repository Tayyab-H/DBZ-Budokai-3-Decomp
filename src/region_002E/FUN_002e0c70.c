#include "m2c_prelude.h"

extern void *D_00470938;

s32 FUN_002e0c70(void) {
    if (D_00470938 == NULL) {
        return 0;
    }
    return M2C_FIELD(D_00470938, s32 *, 8);
}
