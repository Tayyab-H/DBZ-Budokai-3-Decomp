#include "m2c_prelude.h"

extern u8 *D_00470570;
extern u8 *D_0051CD00[8];
extern s32 D_0051CD20[];

s32 FUN_002531b0(void *arg0, s32 *arg1) {
    s32 var_a0;

    var_a0 = 0;
    if ((M2C_FIELD(D_0051CD00[0], s32 *, 4) == 2) && ((*D_0051CD20) == 0)) {
        var_a0 = 1;
    }
    if (M2C_FIELD(D_00470570, s16 *, 0x7EA) & 1) {
        var_a0 = 0;
    }
    *arg1 = var_a0;
    return 1;
}
