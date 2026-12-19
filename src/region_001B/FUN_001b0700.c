#include "m2c_prelude.h"

M2C_UNK FUN_002a89d0();
extern M2C_UNK (*D_004682EC[])();
extern u8 *D_00470570;

s32 FUN_001b0700(void) {
    s16 temp_v1;
    u8 *temp_s0;

    temp_s0 = D_00470570;
    if (temp_s0 == NULL) {
        return 0;
    }
    FUN_002a89d0();
    M2C_FIELD(temp_s0, s8 *, 0x8AAD) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x8AAE) = 1;
    M2C_FIELD(temp_s0, s16 *, 0x8948) = -1;
    M2C_FIELD(temp_s0, s16 *, 0x8944) = 0;
    temp_v1 = M2C_FIELD(temp_s0, s16 *, 0x7E2);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_004682EC[0]();
        break;
    case 5:
        D_004682EC[0]();
        break;
    }
    return 0;
}
