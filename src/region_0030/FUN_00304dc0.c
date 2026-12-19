#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();
extern s8 D_004B4B57[];
extern s8 D_004B4B58[];
extern M2C_UNK D_005CA030[];
extern s8 D_005D0082[];

void FUN_00304dc0(s32 arg0, s32 arg1) {
    memset_001258f8(&(*D_005CA030), 0, 0x6060);
    memcpy_00125740(&(*D_005CA030), arg0, 0x5DD0);
    (*D_004B4B57) = arg1;
    (*D_004B4B58) = 0;
    if (arg1 < 3) {
        (*D_005D0082) = arg1 + 3;
        return;
    }
    (*D_005D0082) = 5;
}
