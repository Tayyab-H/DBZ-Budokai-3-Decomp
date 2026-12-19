#include "m2c_prelude.h"
typedef struct CharacterStateRule CharacterStateRule;

/* 0x1cfc bytes; used by 1 functions; e.g. arg:001D89E0:arg0 */
struct CharacterStateRule {
    u8 pad_0[0x1354];
    s8 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x9a0];
    s8 * unk_1CF8; /* 0x1cf8 */
};
typedef char dbz_size_check_CharacterStateRule[1 - 2 * (sizeof(CharacterStateRule) != 0x1cfc)];


u8 *find_character_state_pair_rule(CharacterStateRule *arg0, s32 arg1) {
    s32 var_t1;
    s8 *temp_v0;
    s8 *var_t0;
    s8 temp_a3;

    var_t0 = arg0->unk_1CF8;
    var_t1 = 0;
loop_1:
    temp_a3 = M2C_FIELD(var_t0, s8 *, 0x64);
    temp_v0 = var_t0 + 0x64;
    if (temp_a3 != -1) {
        if (temp_a3 == M2C_FIELD(arg0->unk_1354, s32 *, 0xB9C)) {
            if (arg1 != -1) {
                if (arg1 == M2C_FIELD(temp_v0, s8 *, 1)) {
                    goto block_6;
                }
                goto block_8;
            }
block_6:
            return temp_v0;
        }
        var_t1 += 1;
        var_t0 += 4;
        if (var_t1 >= 0xC) {
            goto block_8;
        }
        goto loop_1;
    }
block_8:
    return NULL;
}
