#include "m2c_prelude.h"

extern f32 D_0046FD24;
extern f32 D_0046FD28;
extern f32 D_0046FD2C;

void FUN_00133d20(f32 fparg0, f32 fparg1) {
    D_0046FD24 = fparg0;
    D_0046FD28 = fparg1;
    D_0046FD2C = 255.0f / (fparg1 - fparg0);
}
