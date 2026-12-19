#include "m2c_prelude.h"

s32 FUN_001d7bc0(u8 *arg0) {
    s16 temp_v1;

    if (M2C_FIELD(arg0, s8 *, 0x1FF8) == -1) {
        return 0;
    }
    if ((M2C_FIELD(arg0, s8 *, 0x2010) == 0) && (M2C_FIELD(arg0, s8 *, 0xACD) <= 0)) {
        return 0;
    }
    temp_v1 = M2C_FIELD(arg0, s16 *, 0xCAC);
    switch (temp_v1) {
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x29:
    case 0x2A:
    case 0x2B:
        return 0;
    default:
        return 1;
    }
}
