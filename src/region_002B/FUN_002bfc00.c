#include "m2c_prelude.h"

extern void (*D_0046EE30[6])(void);

void FUN_002bfc00(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    if ((temp_v1 >= 0) && (temp_v1 < 6)) {
        D_0046EE30[temp_v1]();
    }
}
