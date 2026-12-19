#include "m2c_prelude.h"

void append_resource_state_tag_words(u8 **arg0, u8 *arg1, s32 arg2) {
    u8 *var_a3;

    var_a3 = *arg0;
    if (arg1 != NULL) {
        if (arg2 & 2) {
            M2C_FIELD(var_a3, s32 *, 0) = 0x50000000;
            M2C_FIELD(var_a3, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
            M2C_FIELD(var_a3, s32 *, 8) = 0;
            M2C_FIELD(var_a3, s32 *, 0xC) = 0;
            var_a3 += 0x10;
        }
        if (arg2 & 1) {
            M2C_FIELD(var_a3, s32 *, 0) = 0x50000000;
            M2C_FIELD(var_a3, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0x14);
            M2C_FIELD(var_a3, s32 *, 8) = 0;
            M2C_FIELD(var_a3, s32 *, 0xC) = 0;
            var_a3 += 0x10;
        }
        *arg0 = var_a3;
    }
}
