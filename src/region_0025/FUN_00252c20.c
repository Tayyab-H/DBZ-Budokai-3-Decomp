#include "m2c_prelude.h"

u8 * FUN_00246ca0();
s32 strncmp_00127e88();
extern M2C_UNK D_0046AE20[];
extern s32 D_0046FE54;

void FUN_00252c20(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;

    temp_s0 = arg0 * 4;
    *(s32 *)(D_0046FE54 + temp_s0) = 0;
    temp_v0 = FUN_00246ca0();
    temp_s1 = ((u8 **)(temp_v0 + 0x20))[M2C_FIELD(temp_v0, s32 *, 8)];
    if (strncmp_00127e88(temp_s1, &(*D_0046AE20), 4) == 0) {
        *(s32 *)(D_0046FE54 + temp_s0) = (int) (temp_s1 + M2C_FIELD(temp_s1, s32 *, 0xC));
        M2C_FIELD((temp_s0 + D_0046FE54), s32 *, 8) = (s32) M2C_FIELD(temp_s1, s32 *, 8);
    }
}
