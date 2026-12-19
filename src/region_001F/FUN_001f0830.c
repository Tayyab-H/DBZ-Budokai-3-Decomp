#include "m2c_prelude.h"

extern s32 D_00470600;
extern s32 D_00470604;
extern s32 D_00470608;

void FUN_001f0830(s32 arg0, s32 arg1) {
    if (D_00470600 == -1) {
        D_00470600 = arg0;
    } else {
        D_00470604 = arg0;
    }
    D_00470608 = arg1;
}
