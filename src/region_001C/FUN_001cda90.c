#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cda90(void *arg0, void *arg1) {
    s32 *temp_a2;

    temp_a2 = M2C_FIELD(arg1, s32 **, 0x2C);
    {s32 i = temp_a2[1] * 4; s32 j = temp_a2[0];
    M2C_FIELD(arg1, s32 *, 0) = *(s32 *)(*(s32 *)((u8 *)(i + D_00470570) + 0x8934) + j * 0x680 + 0xb9c);}
    if (0) M2C_FIELD(arg1, s32 *, 0) = *(s32 *)(*(s32 *)((u8 *)(D_00470570 + (temp_a2[1] << 2)) + 0x8934) + temp_a2[0] * 0x680 + 0xb9c);
    return 1;
}
