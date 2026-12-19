#include "m2c_prelude.h"

extern s32 D_00470668;
extern s32 D_00526440[];

s32 FUN_00209f80(void) {
    s32 temp_v0;

    temp_v0 = D_00526440[D_00470668];
    D_00470668 += 1;
    if (D_00470668 >= 0x800) {
        D_00470668 = 0;
    }
    return temp_v0;
}
