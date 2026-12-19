#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001cdda0(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD(D_00470570, f32 *, 0x8964);
    return 1;
}
