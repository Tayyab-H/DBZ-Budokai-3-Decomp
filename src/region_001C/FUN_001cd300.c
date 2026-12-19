#include "m2c_prelude.h"

extern s8 D_00469260[][2];
extern s32 D_0051CCE0[];
extern s32 D_0051CD20[];

s32 FUN_001cd300(s32 arg0, s32 *arg1) {
    *arg1 = D_00469260[D_0051CCE0[0]][D_0051CD20[0]];
    return 1;
}
