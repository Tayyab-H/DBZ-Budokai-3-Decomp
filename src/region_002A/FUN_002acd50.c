#include "m2c_prelude.h"

extern f32 D_004708F8;
extern u8 D_005BC180[];

s32 FUN_002acd50(s32 **arg0, u8 *arg1) {
    u8 *temp_a2;

    temp_a2 = M2C_FIELD(arg1, u8 **, 0x2C);
    M2C_FIELD(((M2C_FIELD(temp_a2, s32 *, 4) * 0xB0) + (&(*D_005BC180) + (**arg0 * 352))), f32 *, 0x10) = (f32) (M2C_FIELD(temp_a2, f32 *, 0) * D_004708F8);
    return 1;
}
