#include "m2c_prelude.h"

extern void (*D_00469CC0[4])(s32);

void FUN_002183f0(s32 arg0, s32 arg1) {
    if ((arg0 >= 0) && (arg0 < 4)) {
        D_00469CC0[arg0](arg1);
    }
}
