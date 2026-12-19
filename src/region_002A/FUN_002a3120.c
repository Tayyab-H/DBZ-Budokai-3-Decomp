#include "m2c_prelude.h"

M2C_UNK FUN_002987e0();
M2C_UNK FUN_00298e00();
M2C_UNK FUN_00298e10();
M2C_UNK set_global_flag_004705F8();
extern s32 D_004700A0;
extern s32 D_004700A4;

s32 FUN_002a3120(void) {
    FUN_002987e0(0, 0);
    set_global_flag_004705F8();
    if (D_004700A0 != -1) {
        FUN_00298e10(D_004700A0);
        D_004700A0 = -1;
    }
    if (D_004700A4 != -1) {
        FUN_00298e00(D_004700A4);
        D_004700A4 = -1;
    }
    return 1;
}
