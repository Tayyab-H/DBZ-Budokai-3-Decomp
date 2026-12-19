#include "m2c_prelude.h"

extern M2C_UNK D_00450250[];
extern u8 *D_00470570;

void FUN_002523b0(u8 *arg0) {
    s8 temp_a1;
    u8 *temp_a0;

    temp_a1 = M2C_FIELD(D_00470570, s8 *, 0x8975);
    if (temp_a1 != 1) {
        temp_a0 = M2C_FIELD(arg0, u8 **, 0x30);
        (*(void (**)(u8 *, s8))((u8 *)&(*D_00450250) + (M2C_FIELD(M2C_FIELD(temp_a0, u8 **, 0xC), s16 *, 0x10) * 4)))(temp_a0, temp_a1);
    }
}
