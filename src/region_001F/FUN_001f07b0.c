#include "m2c_prelude.h"

extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];

void FUN_001f07b0(s8 arg0) {
    (*D_004B4BB2) = arg0;
    (*D_004B4BB1) = 1;
}
