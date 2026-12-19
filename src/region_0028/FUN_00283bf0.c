#include "m2c_prelude.h"

extern void *D_00470820;

s32 FUN_00283bf0(void) {
    if (D_00470820 != NULL) {
        return M2C_FIELD(D_00470820, s32 *, 0x48);
    }
    return 8;
}
