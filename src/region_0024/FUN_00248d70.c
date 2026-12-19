#include "m2c_prelude.h"

u8 * FUN_00246ca0();
s32 strncmp_00127e88();
extern M2C_UNK D_0046ADC8[];
extern s32 D_0046FE50;

void FUN_00248d70(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;

    temp_s0 = arg0 * 4;
    *(s32 *)(D_0046FE50 + temp_s0) = 0;
    temp_v0 = FUN_00246ca0();
    temp_s1 = ((u8 **)(temp_v0 + 0x20))[M2C_FIELD(temp_v0, s32 *, 0xC)];
    if (strncmp_00127e88(temp_s1, &(*D_0046ADC8), 4) == 0) {
        *(s32 *)(D_0046FE50 + temp_s0) = (int) (temp_s1 + M2C_FIELD(temp_s1, s32 *, 0xC));
        M2C_FIELD((temp_s0 + D_0046FE50), s32 *, 8) = (s32) M2C_FIELD(temp_s1, s32 *, 8);
    }
}
