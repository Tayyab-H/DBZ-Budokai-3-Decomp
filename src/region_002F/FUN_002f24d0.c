#include "m2c_prelude.h"

u8 FUN_002f24d0(void *arg0) {
    if (arg0 == NULL) {
        return 0U;
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), u8 *, 0x170);
}
