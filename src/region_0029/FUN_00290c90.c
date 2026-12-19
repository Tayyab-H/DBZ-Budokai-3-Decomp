#include "m2c_prelude.h"

M2C_UNK FUN_0028f930();
extern void *D_004708A4;

s32 FUN_00290c90(void) {
    if (M2C_FIELD(D_004708A4, s32 *, 0x1AB0) == 0) {
        if (M2C_FIELD(*(void **)((s8 *)D_004708A4 + (M2C_FIELD(D_004708A4, s8 *, 0x1AB5) * 4)), s16 *, 4) != 3) {
            return 1;
        }
        FUN_0028f930(D_004708A4);
        M2C_FIELD(D_004708A4, s32 *, 0x1AB0) = 2;
        goto block_4;
    }
block_4:
    return 0;
}
