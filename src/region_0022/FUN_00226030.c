#include "m2c_prelude.h"

extern void (*D_0046A600[])(s32);

void FUN_00226030(s32 arg0, s32 arg1) {
    void (*temp_v1)(s32);

    temp_v1 = D_0046A600[arg0];
    if (temp_v1 != NULL) {
        temp_v1(arg1);
    }
}
