#include "m2c_prelude.h"

extern f32 D_004B4210[];

s32 FUN_001ccfe0(void *arg0, u8 *arg1) {
    (*D_004B4210) = *M2C_FIELD(arg1, f32 **, 0x2C);
    return 1;
}
