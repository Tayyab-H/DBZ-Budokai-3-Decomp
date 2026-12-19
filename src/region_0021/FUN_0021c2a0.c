#include "m2c_prelude.h"

extern s32 D_00470680;
extern s32 D_00470684;

s32 FUN_0021c2a0(s32 arg0) {
    s32 temp_v1;

    temp_v1 = D_00470684 & D_00470680;
    if ((temp_v1 & 0x80000000) && (arg0 == (arg0 & temp_v1))) {
        return 1;
    }
    return 0;
}
