#include "m2c_prelude.h"

s32 strcmp_00127940();
M2C_UNK strcpy_00127a88();
extern M2C_UNK D_003F00C0[];
extern s32 D_0046FD00;

s32 register_format_dispatch_handler(s32 arg0, s32 arg1) {
    s8 *var_s0;

    if (D_0046FD00 >= 0x1F) {
        return -1;
    }
    var_s0 = &(*D_003F00C0);
loop_3:
    if (strcmp_00127940(var_s0 + 4, arg0) == 0) {
        return 0;
    }
    var_s0 += 8;
    if (M2C_FIELD(var_s0, s32 *, 0) == 0) {
        strcpy_00127a88(var_s0 + 4, arg0);
        M2C_FIELD(var_s0, s32 *, 0) = arg1;
        M2C_FIELD(var_s0, s32 *, 8) = 0;
        D_0046FD00 += 1;
        return 1;
    }
    goto loop_3;
}
