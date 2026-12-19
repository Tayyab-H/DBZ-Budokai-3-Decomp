#include "m2c_prelude.h"

extern s32 D_0047066C;
extern s32 D_00526440[];

void FUN_00209f40(s32 arg0) {
    D_00526440[D_0047066C] = arg0;
    D_0047066C += 1;
    if (D_0047066C >= 0x800) {
        D_0047066C = 0;
    }
}
