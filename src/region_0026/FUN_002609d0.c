#include "m2c_prelude.h"

M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_0058EE50[];

s32 FUN_002609d0(u8 *arg0, u8 *arg1) {
    s32 *temp_s0;
    s32 temp_a0;

    temp_s0 = (s32 *)D_0058EE50 + *M2C_FIELD(arg1, s32 **, 0x2C);
    temp_a0 = *temp_s0;
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *temp_s0 = 0;
    }
    return 1;
}
