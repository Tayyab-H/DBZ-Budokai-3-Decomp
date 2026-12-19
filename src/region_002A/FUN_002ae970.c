#include "m2c_prelude.h"

M2C_UNK FUN_002ae810();
extern u8 D_005BCD20[];

s32 FUN_002ae970(s32 **arg0, u8 *arg1) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 var_s1;
    s32 var_s0;

    temp_a1 = *M2C_FIELD(arg1, s32 **, 0x2C);
    if (temp_a1 != -1) {
        temp_a1_2 = **arg0;
        FUN_002ae810((temp_a1 * 0x28) + (&(*D_005BCD20) + (temp_a1_2 * 0xA0)), temp_a1_2);
    } else {
        var_s1 = 0;
        var_s0 = 0;
        do {
            FUN_002ae810(var_s0 + (&(*D_005BCD20) + (**arg0 * 0xA0)));
            var_s1 += 1;
            var_s0 += 0x28;
        } while (var_s1 < 4);
    }
    return 1;
}
