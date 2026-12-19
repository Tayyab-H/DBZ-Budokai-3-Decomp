#include "m2c_prelude.h"

M2C_UNK FUN_002aedc0();
extern u8 D_005ABA80[];

s32 FUN_002aeef0(s32 **arg0, u8 *arg1) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_s1;
    s32 var_s0;

    temp_a1 = *M2C_FIELD(arg1, s32 **, 0x2C);
    if (temp_a1 != -1) {
        temp_a1_2 = **arg0;
        FUN_002aedc0((temp_a1 * 0x20E0) + (&(*D_005ABA80) + (temp_a1_2 * 0x8380)), temp_a1_2);
    } else {
        var_s1 = 0;
        var_s0 = 0;
        do {
            FUN_002aedc0(var_s0 + (&(*D_005ABA80) + (**arg0 * 0x8380)));
            var_s1 += 1;
            var_s0 += 0x20E0;
        } while (var_s1 < 4);
    }
    return 1;
}
