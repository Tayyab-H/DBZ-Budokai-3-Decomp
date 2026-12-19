#include "m2c_prelude.h"

M2C_UNK FUN_002a11c0();
s32 FUN_002a1390();
extern M2C_UNK D_005AB610[];

s32 FUN_002a4a30(s32 **arg0) {
    s32 temp_s2;
    register s32 var_s1;
    register s32 temp_v0;
    u8 *var_s2;

    temp_s2 = **arg0;
    temp_v0 = FUN_002a1390();
    var_s1 = 0;
    if (0 < temp_v0) {
        var_s2 = (u8 *)&(*D_005AB610) + (temp_s2 * 240);
        do {
            FUN_002a11c0(var_s1, M2C_FIELD(var_s2, s32 *, 4), ((var_s1 + 1) << 8) + 0x800000);
            var_s1 += 1;
            var_s2 += 0x18;
        } while (var_s1 < temp_v0);
    }
    return 1;
}
