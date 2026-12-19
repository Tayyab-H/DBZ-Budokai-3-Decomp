#include "m2c_prelude.h"

void FUN_002a8a20(s16 *arg0) {
    s16 *var_a0;
    s16 temp_v1;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = 0;
    do {
        temp_v1 = *var_a0;
        if (temp_v1 > 0) {
            *var_a0 = temp_v1 & 0xFFF;
        }
        var_a1 += 1;
        var_a0 += 1;
    } while (var_a1 < 7);
}
